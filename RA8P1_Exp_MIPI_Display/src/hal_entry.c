#include "hal_data.h"
#include "attitude.h"
#include <math.h>
#include "lvgl.h"
#include "lv_demos.h"
#include "src/draw/sw/lv_draw_sw_utils.h"

enum { IMAGE_WIDTH = 222, IMAGE_HEIGHT = 480 };

static uint16_t landscape_frame[IMAGE_WIDTH][IMAGE_HEIGHT] BSP_ALIGN_VARIABLE(64);
static unsigned int next_scan_buffer = 1U;
static lv_obj_t * cube_lines[12];
static lv_point_precise_t cube_edges[12][2];
static lv_obj_t * axis_lines[3];
static lv_obj_t * axis_labels[3];
static lv_point_precise_t arrows[3][5];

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

/* 在中断中记录 DSI 命令完成或传输错误，由初始化流程读取�? */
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

/* 用行检测确认扫描已开始，并捕获图层下満�? */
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

/* 最多等�? 100 ms，若中断已报告显示错误则提前返回�? */
static fsp_err_t wait_event(volatile bool const * flag)
{
    for (unsigned int ms = 0; ms < 100 && !*flag && FSP_SUCCESS == display_error; ++ms)
    {
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }
    return display_error != FSP_SUCCESS ? display_error : (*flag ? FSP_SUCCESS : FSP_ERR_TIMEOUT);
}

/* 静态图片测试：�? GLCDC 行跨度将 RGB565 图像写入首个帧缓冲�? */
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

/* 为旧版风景动画生成周期为 256 的整数近似波彀�? */
static int wave(uint32_t phase)
{
    int x = (int) (phase & 127U);
    int amplitude = x * (128 - x) / 32;
    return (phase & 128U) ? -amplitude : amplitude;
}

/* 将十分之一 FPS 数值直接绘制到旧版动画的像素缓冲�? */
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

/* 在指定后台缓冲中绘制一帧程序生成的风景，不经过 LVGL�? */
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

/* 提交换帧并等待垂直同步，确保旧的扫描缓冲可以安全复用�? */
static fsp_err_t present_frame(uint8_t * pixels)
{
    for (unsigned int ms = 0; ; ++ms)
    {
        fsp_err_t err = R_GLCDC_BufferChange(&g_display_ctrl, pixels, DISPLAY_FRAME_LAYER_1);
        if (FSP_SUCCESS == err) { break; }
        if (FSP_ERR_INVALID_UPDATE_TIMING != err || ms == 100) { return err; }
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }
    /* PVEN clears at VSync when GLCDC has released the previous front buffer. */
    for (unsigned int ms = 0; R_GLCDC->GR[DISPLAY_FRAME_LAYER_1].VEN_b.PVEN; ++ms)
    {
        if (ms == 100) { return FSP_ERR_TIMEOUT; }
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }
    return display_error;
}

/* 从内核周期计数器获取 LVGL 毫秒时基，保留不足一毫秒的余量�? */
static uint32_t lvgl_tick_ms(void)
{
    static uint32_t last_cycle;
    static uint32_t ticks;
    uint32_t cycles_per_ms = SystemCoreClock / 1000U;
    uint32_t ms = (DWT->CYCCNT - last_cycle) / cycles_per_ms;
    last_cycle += ms * cycles_per_ms;
    ticks += ms;
    return ticks;
}

/* 将固定横屏画布旋转到面板的物理扫描方向，再提交给 GLCDC�? */
static void flush_lvgl_frame(lv_display_t * display, const lv_area_t * area, uint8_t * pixels)
{
    FSP_PARAMETER_NOT_USED(area);
    uint8_t * scan = fb_background[next_scan_buffer];
    lv_draw_sw_rotate(pixels, scan, IMAGE_HEIGHT, IMAGE_WIDTH, sizeof(landscape_frame[0]),
                      DISPLAY_BUFFER_STRIDE_BYTES_INPUT0, LV_DISPLAY_ROTATION_270, LV_COLOR_FORMAT_RGB565);
    pixels = scan;
#if BSP_CFG_DCACHE_ENABLED
    SCB_CleanDCache_by_Addr(pixels, sizeof(fb_background[0]));
#endif
    __DSB();
    fsp_err_t err = present_frame(pixels);
    if (err != FSP_SUCCESS) { display_error = err; }
    else { next_scan_buffer = pixels == fb_background[0] ? 1U : 0U; }
    lv_display_flush_ready(display);
}

/* Project the calibrated pose onto the cube and its body-fixed axes. */
static void update_cube(const float q[4])
{
    float w = q[0], x = q[1], y = q[2], z = q[3];

    /* 八个顶点和三个正轴端点共用同一投影，相机略偏向一侧以分开 Y、Z�? */
    lv_point_precise_t points[11];
    float axis_depth[3];
    for (unsigned int i = 0; i < 11; ++i)
    {
        float u = (i & 1U) ? 58 : -58, v = (i & 2U) ? 33 : -33, t = (i & 4U) ? 14 : -14;
        if (i >= 8) { u = i == 8 ? 78 : 0; v = i == 9 ? 73 : 0; t = i == 10 ? 65 : 0; }
        float rx = (1-2*(y*y+z*z))*u + 2*(x*y-w*z)*v + 2*(x*z+w*y)*t;
        float ry = 2*(x*y+w*z)*u + (1-2*(x*x+z*z))*v + 2*(y*z-w*x)*t;
        float rz = 2*(x*z-w*y)*u + 2*(y*z+w*x)*v + (1-2*(x*x+y*y))*t;
        float side = 0.8f*rx + 0.6f*rz;
        float back = 0.8f*rz - 0.6f*rx;
        float depth = 0.8f*back - 0.6f*ry;
        float scale = 200/(220-depth);
        points[i].x = (int32_t)(100 + side*scale);
        points[i].y = (int32_t)(85 - (0.8f*ry+0.6f*back)*scale);
        if (i >= 8) { axis_depth[i - 8] = depth; }
    }
    static const uint8_t ends[12][2] = {{0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7}};
    for (unsigned int i = 0; i < 12; ++i)
    {
        cube_edges[i][0] = points[ends[i][0]];
        cube_edges[i][1] = points[ends[i][1]];
        lv_line_set_points(cube_lines[i], cube_edges[i], 2);
    }
    static const char * const names[3][3] = {{"+X","+X OUT","+X IN"},{"+Y","+Y OUT","+Y IN"},{"+Z","+Z OUT","+Z IN"}};
    for (unsigned int i = 0; i < 3; ++i)
    {
        lv_point_precise_t tip = points[8 + i];
        float dx = (float)tip.x - 100, dy = (float)tip.y - 85;
        float length = sqrtf(dx*dx + dy*dy);
        lv_point_precise_t * p = arrows[i];
        p[0] = (lv_point_precise_t){100, 85};
        p[1] = tip;
        unsigned int marker = 0;
        if (length >= 10)
        {
            dx /= length; dy /= length;
            p[2] = (lv_point_precise_t){(int32_t)((float)tip.x-9*dx+5*dy), (int32_t)((float)tip.y-9*dy-5*dx)};
            p[3] = tip;
            p[4] = (lv_point_precise_t){(int32_t)((float)tip.x-9*dx-5*dy), (int32_t)((float)tip.y-9*dy+5*dx)};
        }
        else { marker = axis_depth[i] > 0 ? 1U : 2U; }
        lv_line_set_points(axis_lines[i], p, marker ? 2U : 5U);
        lv_label_set_text_static(axis_labels[i], names[i][marker]);
        lv_obj_set_pos(axis_labels[i], (int32_t)tip.x + 3, (int32_t)tip.y + (dy < 0 ? -15 : 0));
    }
}

/* 周期读取六轴数据；错误时暂停姿态积分并显示诊断，通信失败后重试�? */
static void gyro_update(lv_timer_t * timer)
{
    static bool ready;
    static uint32_t last;
    static bool continuous;
    static attitude_t attitude;
    lv_obj_t * label = lv_timer_get_user_data(timer);
    uint8_t id = 0;
    fsp_err_t err = ready ? FSP_SUCCESS : icm42670p_init(&id);
    icm42670p_motion_t sample;
    if (err == FSP_SUCCESS) { err = icm42670p_read_motion(&sample); }
    if (err != FSP_SUCCESS) { continuous = false; }
    if (err != FSP_SUCCESS && err != FSP_ERR_INVALID_DATA)
    {
        ready = false;
        if (err == FSP_ERR_INVALID_HW_CONDITION)
        {
            lv_label_set_text_fmt(label, "Wrong ID: 0x%02X\nExpected: 0x67", (unsigned int) id);
        }
        else
        {
            lv_label_set_text_fmt(label, "I2C %s (%u)\nCheck SW400 / pull-ups",
                                  err == FSP_ERR_NOT_FOUND ? "NACK" : "bus error", (unsigned int) err);
        }
        lv_timer_set_period(timer, 1000);
        return;
    }
    if (!ready) { lv_timer_set_period(timer, 33); }
    ready = true;
    if (err == FSP_ERR_INVALID_DATA)
    {
        lv_label_set_text_static(label, "Waiting for valid sample");
        return;
    }
    uint32_t now = lv_tick_get();
    uint32_t elapsed = now - last;
    bool calibrated = attitude_step(&attitude, &sample, continuous && elapsed <= 200U ? (float)elapsed * 0.001f : 0.0f);
    continuous = true;
    last = now;
    if (!calibrated)
    {
        lv_label_set_text_static(label, "Calibrating...\nKeep board still");
        return;
    }
    update_cube(attitude.q);
    const int * rate = sample.rate_tenths;
    lv_label_set_text_fmt(label, "X   %s%d.%d deg/s     %d mg\nY   %s%d.%d deg/s     %d mg\nZ   %s%d.%d deg/s     %d mg",
                          rate[0] < 0 ? "-" : "", LV_ABS(rate[0]) / 10, LV_ABS(rate[0]) % 10, sample.accel_mg[0],
                          rate[1] < 0 ? "-" : "", LV_ABS(rate[1]) / 10, LV_ABS(rate[1]) % 10, sample.accel_mg[1],
                          rate[2] < 0 ? "-" : "", LV_ABS(rate[2]) / 10, LV_ABS(rate[2]) % 10, sample.accel_mg[2]);
}

/* 创建固定横屏、线框模型和传感器定时器，并运行 LVGL 事件循环�? */
static fsp_err_t show_lvgl_screen(void)
{
    lv_init();
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    lv_tick_set_cb(lvgl_tick_ms);
    int32_t width = g_display_cfg.output.htiming.display_cyc;
    int32_t height = g_display_cfg.output.vtiming.display_cyc;
    if (width != IMAGE_WIDTH || height != IMAGE_HEIGHT ||
        width > DISPLAY_HSIZE_INPUT0 || height > DISPLAY_VSIZE_INPUT0)
    {
        return FSP_ERR_INVALID_SIZE;
    }
    lv_display_t * display = lv_display_create(height, width);
    if (!display) { return FSP_ERR_OUT_OF_MEMORY; }
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers_with_stride(display, landscape_frame, NULL, sizeof(landscape_frame),
                                       sizeof(landscape_frame[0]), LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(display, flush_lvgl_frame);

    /* lv_demo_widgets(); */
    lv_obj_t * screen = lv_display_get_screen_active(display);
    lv_obj_t * title = lv_label_create(screen);
    lv_obj_t * rates = lv_label_create(screen);
    if (!title || !rates) { return FSP_ERR_OUT_OF_MEMORY; }
    lv_label_set_text_static(title, "ICM-42670-P   /   3D ATTITUDE");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    lv_label_set_text_static(rates, "Connecting...");
    lv_obj_align(rates, LV_ALIGN_RIGHT_MID, -12, 0);
    for (unsigned int i = 0; i < 12; ++i)
    {
        cube_lines[i] = lv_line_create(screen);
        if (!cube_lines[i]) { return FSP_ERR_OUT_OF_MEMORY; }
        lv_obj_set_size(cube_lines[i], 200, 170);
        lv_obj_align(cube_lines[i], LV_ALIGN_LEFT_MID, 10, 4);
        lv_obj_set_style_line_width(cube_lines[i], 2, 0);
        lv_obj_set_style_line_color(cube_lines[i], lv_color_hex(i < 4 ? 0x3569AB : i < 8 ? 0x00A88D : 0xDB812B), 0);
    }
    static const uint32_t colors[] = {0xDD3038, 0x16803C, 0x245DD9};
    for (unsigned int i = 0; i < 3; ++i)
    {
        axis_lines[i] = lv_line_create(screen);
        if (!axis_lines[i]) { return FSP_ERR_OUT_OF_MEMORY; }
        lv_obj_set_size(axis_lines[i], 200, 170);
        lv_obj_align(axis_lines[i], LV_ALIGN_LEFT_MID, 10, 4);
        lv_obj_remove_flag(axis_lines[i], LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(axis_lines[i], LV_OBJ_FLAG_OVERFLOW_VISIBLE);
        lv_obj_set_style_line_color(axis_lines[i], lv_color_hex(colors[i]), 0);
        lv_obj_set_style_line_width(axis_lines[i], 4, 0);
        axis_labels[i] = lv_label_create(axis_lines[i]);
        if (!axis_labels[i]) { return FSP_ERR_OUT_OF_MEMORY; }
        lv_label_set_text_static(axis_labels[i], "");
        lv_obj_set_style_text_color(axis_labels[i], lv_color_hex(colors[i]), 0);
    }
    lv_timer_t * sensor_timer = lv_timer_create(gyro_update, 33, rates);
    if (!sensor_timer) { return FSP_ERR_OUT_OF_MEMORY; }
    lv_timer_ready(sensor_timer);
    lv_refr_now(display);
    if (display_error != FSP_SUCCESS) { return display_error; }
    while (FSP_SUCCESS == display_error)
    {
        uint32_t wait_ms = lv_timer_handler();
        if (wait_ms != 0U)
        {
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }
    }
    return display_error;
}

/* 旧版风景动画入口：交替绘制两块帧缓冲，用内核周期统计 FPS�? */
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
        fsp_err_t err = present_frame(fb_background[back]);
        if (FSP_SUCCESS != err) { return err; }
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

/* 复位面板，按顺序发�? DCS 初始化命令，确认首帧扫描后打开背光�? */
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

    /* Panel commands must run between GLCDC Open and Start. */
    static display_cfg_t animation_display_cfg;
    animation_display_cfg = g_display_cfg;
    animation_display_cfg.p_callback = glcdc_callback;
    err = R_GLCDC_Open(&g_display_ctrl, &animation_display_cfg);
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
 * 裸机应用入口：启动显示硬件并运行六轴演示；显示出错时保留错误码供调试�?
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
    // display_error = animate();
    display_error = show_lvgl_screen();
    while (true) { __WFI(); }
    R_BSP_SoftwareDelay(5,BSP_DELAY_UNITS_MILLISECONDS);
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
