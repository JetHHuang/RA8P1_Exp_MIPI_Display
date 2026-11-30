#include "hal_data.h"

enum { IMAGE_WIDTH = 222, IMAGE_HEIGHT = 480 };

static const uint16_t image_rgb565[IMAGE_WIDTH * IMAGE_HEIGHT] =
{
#include "image_rgb565.inc"
};

/* ST7796U DCS payloads. Keep each payload word-aligned for the DSI bus master. */
static const struct
{
    uint8_t data[15];
    uint8_t size;
} panel_init[] BSP_ALIGN_VARIABLE(4) =
{
    {{0x11}, 1},
    {{0xF0, 0xC3}, 2}, {{0xF0, 0x96}, 2}, {{0x36, 0x48}, 2},
    {{0x3A, 0x55}, 2}, {{0xB4, 0x01}, 2}, {{0xB6, 0x8A, 0x07, 0x3B}, 4},
    {{0xB7, 0xC6}, 2}, {{0xB9, 0x02, 0xE0}, 3}, {{0xC0, 0xC0, 0x64}, 3},
    {{0xC1, 0x1D}, 2}, {{0xC2, 0xA7}, 2}, {{0xC5, 0x18}, 2},
    {{0xE8, 0x40, 0x8A, 0x00, 0x00, 0x29, 0x19, 0xA5, 0x33}, 9},
    {{0xE0, 0xF0, 0x0B, 0x12, 0x09, 0x0A, 0x26, 0x39, 0x54, 0x4E, 0x38, 0x13, 0x13, 0x2E, 0x34}, 15},
    {{0xE1, 0xF0, 0x10, 0x15, 0x0D, 0x0C, 0x07, 0x38, 0x43, 0x4D, 0x3A, 0x16, 0x15, 0x30, 0x35}, 15},
    {{0xF0, 0x3C}, 2}, {{0xF0, 0x69}, 2}, {{0x35, 0x00}, 2}, {{0x29}, 1}, {{0x21}, 1},
    {{0x2A, 0x00, 0x31, 0x01, 0x0E}, 5}, {{0x2B, 0x00, 0x00, 0x01, 0xDF}, 5}, {{0x2C}, 1}
};

static volatile bool command_done;
static volatile bool frame_seen;
static volatile fsp_err_t display_error;

void mipi_dsi_callback(mipi_dsi_callback_args_t * p_args)
{
    if (MIPI_DSI_EVENT_SEQUENCE_0 == p_args->event)
    {
        uint32_t normal = MIPI_DSI_SEQUENCE_STATUS_RUNNING | MIPI_DSI_SEQUENCE_STATUS_ACTIONS_FINISHED |
                          MIPI_DSI_SEQUENCE_STATUS_DESCRIPTORS_FINISHED;
        if (p_args->tx_status & ~normal)
        {
            display_error = FSP_ERR_ABORTED;
        }
        if (p_args->tx_status & MIPI_DSI_SEQUENCE_STATUS_DESCRIPTORS_FINISHED)
        {
            command_done = true;
        }
    }
    else if (MIPI_DSI_EVENT_FATAL == p_args->event ||
             (MIPI_DSI_EVENT_VIDEO == p_args->event &&
              (p_args->video_status & (MIPI_DSI_VIDEO_STATUS_UNDERFLOW | MIPI_DSI_VIDEO_STATUS_OVERFLOW |
                                       MIPI_DSI_VIDEO_STATUS_TIMING_ERROR))))
    {
        display_error = FSP_ERR_ABORTED;
    }
}

void glcdc_callback(display_callback_args_t * p_args)
{
    if (DISPLAY_EVENT_LINE_DETECTION == p_args->event)
    {
        frame_seen = true;
    }
    else if (DISPLAY_EVENT_GR1_UNDERFLOW == p_args->event)
    {
        display_error = FSP_ERR_ABORTED;
    }
}

static fsp_err_t wait_event(volatile bool const * flag)
{
    for (unsigned int ms = 0; ms < 100 && !*flag && FSP_SUCCESS == display_error; ++ms)
    {
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }
    return display_error != FSP_SUCCESS ? display_error : (*flag ? FSP_SUCCESS : FSP_ERR_TIMEOUT);
}

static fsp_err_t render_image(void)
{
    if (IMAGE_WIDTH != g_display_cfg.output.htiming.display_cyc ||
        IMAGE_HEIGHT != g_display_cfg.output.vtiming.display_cyc ||
        IMAGE_WIDTH > DISPLAY_HSIZE_INPUT0 || IMAGE_HEIGHT > DISPLAY_VSIZE_INPUT0)
    {
        return FSP_ERR_INVALID_SIZE;
    }

    uint8_t * pixels = fb_background[0];
    for (unsigned int y = 0; y < IMAGE_HEIGHT; ++y)
    {
        uint8_t * row = pixels + y * DISPLAY_BUFFER_STRIDE_BYTES_INPUT0;
        for (unsigned int x = 0; x < IMAGE_WIDTH; ++x)
        {
            uint16_t color = image_rgb565[y * IMAGE_WIDTH + x];
            row[2U * x] = (uint8_t) color;
            row[2U * x + 1U] = (uint8_t) (color >> 8);
        }
    }
#if BSP_CFG_DCACHE_ENABLED
    SCB_CleanDCache_by_Addr(pixels, sizeof(fb_background[0]));
#endif
    __DSB();
    return FSP_SUCCESS;
}

static int wave(uint32_t phase)
{
    int x = (int) (phase & 127U);
    int amplitude = x * (128 - x) / 32;
    return (phase & 128U) ? -amplitude : amplitude;
}

static void draw_fps(uint8_t * pixels, unsigned int tenths)
{
    enum { F = 10, P, S, SPACE, DASH, DOT };
    static const uint8_t glyph[][5] =
    {
        {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7},
        {5, 5, 7, 1, 1}, {7, 4, 7, 1, 7}, {7, 4, 7, 5, 7}, {7, 1, 1, 1, 1},
        {7, 5, 7, 5, 7}, {7, 5, 7, 1, 7}, {7, 4, 6, 4, 4}, {7, 5, 7, 4, 4},
        {7, 4, 7, 1, 7}, {0, 0, 0, 0, 0}, {0, 0, 7, 0, 0}, {0, 0, 0, 0, 2}
    };
    unsigned int text[] = {F, P, S, SPACE, DASH, DASH, DOT, DASH};
    if (tenths != UINT32_MAX)
    {
        text[4] = tenths >= 100U ? tenths / 100U % 10U : SPACE;
        text[5] = tenths / 10U % 10U;
        text[7] = tenths % 10U;
    }
    for (unsigned int y = 0; y < 15; ++y)
    {
        uint8_t * row = pixels + (8U + y) * DISPLAY_BUFFER_STRIDE_BYTES_INPUT0 + 8U * 2U;
        for (unsigned int x = 0; x < 12U * (sizeof(text) / sizeof(text[0])); ++x)
        {
            unsigned int bit = 4U >> ((x / 3U) % 4U);
            uint16_t color = (glyph[text[x / 12U]][y / 3U] & bit) ? 0xBFFF : 0x0806;
            row[2U * x] = (uint8_t) color;
            row[2U * x + 1U] = (uint8_t) (color >> 8);
        }
    }
}

static void render_scene(unsigned int buffer, uint32_t tick, unsigned int fps_tenths)
{
    int width = g_display_cfg.output.htiming.display_cyc;
    int height = DISPLAY_VSIZE_INPUT0;
    int horizon = height * 3 / 5;
    int sun_y = horizon - height / 7 + wave(tick) / 16;
    int radius = width / 4;
    uint8_t * pixels = fb_background[buffer];
    static int16_t ridge[DISPLAY_HSIZE_INPUT0];
    for (int x = 0; x < width; ++x)
    {
        ridge[x] = (int16_t) (horizon - 22 + wave((uint32_t) x * 2U + tick) / 8 +
                              wave((uint32_t) x * 5U + tick * 2U) / 14);
    }

    for (int y = 0; y < height; ++y)
    {
        uint8_t * row = pixels + (unsigned int) y * DISPLAY_BUFFER_STRIDE_BYTES_INPUT0;
        int depth = y - horizon;
        int dy = y - sun_y;
        int disc = radius * radius - dy * dy;
        uint16_t sky = (uint16_t) (((2 + y * 12 / horizon) << 11) | (4 << 5) | (9 + y * 8 / horizon));
        uint16_t sunlight = (uint16_t) (0xF800 | ((42 - dy * 21 / radius) & 63) << 5 | 7);
        /* Inverse depth keeps distant crossbars close together at the vanishing point. */
        unsigned int grid = depth > 0 ? (uint32_t) (8192 / (depth + 12)) + tick * 2U : 0U;
        int spacing = 5 + (depth > 0 ? depth / 2 : 0);
        int stripe = -width / 2 + wave(tick) * spacing / 256;
        for (int x = 0; x < width; ++x)
        {
            uint16_t color;
            if (depth < 0)
            {
                int dx = x - width / 2;
                color = sky;
                if (dx * dx <= disc && (dy < 0 || dy % 10 >= 2 + dy / 18))
                {
                    color = sunlight;
                }
                if (y >= ridge[x]) { color = y == ridge[x] ? 0xC19B : 0x1889; }
            }
            else
            {
                color = (uint16_t) (0x1009 + depth / 24);
                if (stripe % spacing == 0) { color = 0x281F; }
                if (depth == 0 || (grid & 31U) <= 1U) { color = 0x0F9F; }
                ++stripe;
            }
            row[2 * x] = (uint8_t) color;
            row[2 * x + 1] = (uint8_t) (color >> 8);
        }
    }
    for (unsigned int i = 0; i < 53; ++i)
    {
        unsigned int x = (i * 137U + tick / (2U + i % 3U)) % (unsigned int) width;
        unsigned int y = (i * i * 19U + 7U) % (unsigned int) (horizon / 2);
        unsigned int pos = y * DISPLAY_BUFFER_STRIDE_BYTES_INPUT0 + 2U * x;
        uint16_t star = wave(tick * 3U + i * 17U) > 40 ? 0xDFFF : 0x8417;
        pixels[pos] = (uint8_t) star;
        pixels[pos + 1] = (uint8_t) (star >> 8);
    }
    draw_fps(pixels, fps_tenths);
#if BSP_CFG_DCACHE_ENABLED
    SCB_CleanDCache_by_Addr(pixels, sizeof(fb_background[0]));
#endif
    __DSB();
}

static fsp_err_t __attribute__((unused)) animate(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    uint32_t start = DWT->CYCCNT;
    uint32_t frames = 0;
    unsigned int fps_tenths = UINT32_MAX;
    for (uint32_t tick = 1; FSP_SUCCESS == display_error; ++tick)
    {
        unsigned int back = tick & 1U;
        render_scene(back, tick, fps_tenths);
        fsp_err_t err;
        for (unsigned int ms = 0; ; ++ms)
        {
            err = R_GLCDC_BufferChange(&g_display_ctrl, fb_background[back], DISPLAY_FRAME_LAYER_1);
            if (FSP_ERR_INVALID_UPDATE_TIMING != err || ms == 100) { break; }
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }
        if (FSP_SUCCESS != err) { return err; }
        /* PVEN clears at VSync when GLCDC has released the previous front buffer. */
        for (unsigned int ms = 0; R_GLCDC->GR[DISPLAY_FRAME_LAYER_1].VEN_b.PVEN; ++ms)
        {
            if (ms == 100) { return FSP_ERR_TIMEOUT; }
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }
        ++frames;
        uint32_t now = DWT->CYCCNT;
        uint32_t elapsed = now - start;
        if (elapsed >= SystemCoreClock)
        {
            fps_tenths = (unsigned int) (((uint64_t) frames * 10U * SystemCoreClock + elapsed / 2U) / elapsed);
            start = now;
            frames = 0;
        }
    }
    return display_error;
}

static fsp_err_t start_display(void)
{
    fsp_err_t err = R_IOPORT_PinWrite(&g_ioport_ctrl, DISP_RESET, BSP_IO_LEVEL_LOW);
    if (FSP_SUCCESS != err) { return err; }
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_MILLISECONDS);
    err = R_IOPORT_PinWrite(&g_ioport_ctrl, DISP_RESET, BSP_IO_LEVEL_HIGH);
    if (FSP_SUCCESS != err) { return err; }
    R_BSP_SoftwareDelay(120, BSP_DELAY_UNITS_MILLISECONDS);

//    err = render_image();
//    if (FSP_SUCCESS != err) { return err; }

    err = R_GLCDC_Open(&g_display_ctrl, &g_display_cfg);
    if (FSP_SUCCESS != err) { return err; }
    for (unsigned int i = 0; i < sizeof(panel_init) / sizeof(panel_init[0]); ++i)
    {
        uint8_t size = panel_init[i].size;
        mipi_dsi_cmd_t cmd =
        {
            .cmd_id = size == 1 ? MIPI_CMD_ID_DCS_SHORT_WRITE_0_PARAM :
                      size == 2 ? MIPI_CMD_ID_DCS_SHORT_WRITE_1_PARAM : MIPI_CMD_ID_DCS_LONG_WRITE,
            .flags = MIPI_DSI_CMD_FLAG_LOW_POWER, .p_tx_buffer = panel_init[i].data, .tx_len = size
        };
        command_done = false;
        err = R_MIPI_DSI_Command(&g_mipi_dsi0_ctrl, &cmd);
        if (FSP_SUCCESS != err) { return err; }
        err = wait_event(&command_done);
        if (FSP_SUCCESS != err) { return err; }
        if (0x11 == panel_init[i].data[0])
        {
            R_BSP_SoftwareDelay(120, BSP_DELAY_UNITS_MILLISECONDS);
        }
    }
    err = R_GLCDC_Start(&g_display_ctrl);
    if (FSP_SUCCESS != err) { return err; }
    err = wait_event(&frame_seen);
    if (FSP_SUCCESS != err) { return err; }
    return R_IOPORT_PinWrite(&g_ioport_ctrl, DISP_BLEN, BSP_IO_LEVEL_HIGH);
}

#if (1 == BSP_MULTICORE_PROJECT) && BSP_TZ_SECURE_BUILD
bsp_ipc_semaphore_handle_t g_core_start_semaphore =
{
    .semaphore_num = 0
};
#endif

/*******************************************************************************************************************//**
 * main() is generated by the RA Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
void hal_entry(void)
{
    fsp_err_t err = start_display();
    if (FSP_SUCCESS != err)
    {
        display_error = err;
        while (true) { __WFI(); }
    }

    /* Wake up 2nd core if this is first core and we are inside a multicore project. */
#if (0 == _RA_CORE) && (1 == BSP_MULTICORE_PROJECT) && !BSP_TZ_NONSECURE_BUILD

#if BSP_TZ_SECURE_BUILD
    /* Take semaphore so 2nd core can clear it */
    R_BSP_IpcSemaphoreTake(&g_core_start_semaphore);
#endif

    R_BSP_SecondaryCoreStart();

#if BSP_TZ_SECURE_BUILD
    /* Wait for 2nd core to start and clear semaphore */
    while(FSP_ERR_IN_USE == R_BSP_IpcSemaphoreTake(&g_core_start_semaphore))
    {
        ;
    }
#endif
#endif

#if (1 == _RA_CORE) && (1 == BSP_MULTICORE_PROJECT) && BSP_TZ_SECURE_BUILD
    /* Signal to 1st core that 2nd core has started */
    R_BSP_IpcSemaphoreGive(&g_core_start_semaphore);
#endif

#if BSP_TZ_SECURE_BUILD
    /* Enter non-secure code */
    R_BSP_NonSecureEnter();
#endif
    //render_image();
    display_error = animate();
    while (true) { __WFI(); }
}

#if BSP_TZ_SECURE_BUILD

FSP_CPP_HEADER
BSP_CMSE_NONSECURE_ENTRY void template_nonsecure_callable ();

/* Trustzone Secure Projects require at least one nonsecure callable function in order to build (Remove this if it is not required to build). */
BSP_CMSE_NONSECURE_ENTRY void template_nonsecure_callable ()
{

}
FSP_CPP_FOOTER

#endif
