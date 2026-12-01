################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/fsp/src/bsp/mcu/all/bsp_clocks.c \
../ra/fsp/src/bsp/mcu/all/bsp_common.c \
../ra/fsp/src/bsp/mcu/all/bsp_delay.c \
../ra/fsp/src/bsp/mcu/all/bsp_group_irq.c \
../ra/fsp/src/bsp/mcu/all/bsp_guard.c \
../ra/fsp/src/bsp/mcu/all/bsp_io.c \
../ra/fsp/src/bsp/mcu/all/bsp_ipc.c \
../ra/fsp/src/bsp/mcu/all/bsp_irq.c \
../ra/fsp/src/bsp/mcu/all/bsp_macl.c \
../ra/fsp/src/bsp/mcu/all/bsp_ospi_b.c \
../ra/fsp/src/bsp/mcu/all/bsp_register_protection.c \
../ra/fsp/src/bsp/mcu/all/bsp_sbrk.c \
../ra/fsp/src/bsp/mcu/all/bsp_sdram.c \
../ra/fsp/src/bsp/mcu/all/bsp_security.c 

C_DEPS += \
./ra/fsp/src/bsp/mcu/all/bsp_clocks.d \
./ra/fsp/src/bsp/mcu/all/bsp_common.d \
./ra/fsp/src/bsp/mcu/all/bsp_delay.d \
./ra/fsp/src/bsp/mcu/all/bsp_group_irq.d \
./ra/fsp/src/bsp/mcu/all/bsp_guard.d \
./ra/fsp/src/bsp/mcu/all/bsp_io.d \
./ra/fsp/src/bsp/mcu/all/bsp_ipc.d \
./ra/fsp/src/bsp/mcu/all/bsp_irq.d \
./ra/fsp/src/bsp/mcu/all/bsp_macl.d \
./ra/fsp/src/bsp/mcu/all/bsp_ospi_b.d \
./ra/fsp/src/bsp/mcu/all/bsp_register_protection.d \
./ra/fsp/src/bsp/mcu/all/bsp_sbrk.d \
./ra/fsp/src/bsp/mcu/all/bsp_sdram.d \
./ra/fsp/src/bsp/mcu/all/bsp_security.d 

CREF += \
RA8P1_Exp_MIPI_Display.cref 

OBJS += \
./ra/fsp/src/bsp/mcu/all/bsp_clocks.o \
./ra/fsp/src/bsp/mcu/all/bsp_common.o \
./ra/fsp/src/bsp/mcu/all/bsp_delay.o \
./ra/fsp/src/bsp/mcu/all/bsp_group_irq.o \
./ra/fsp/src/bsp/mcu/all/bsp_guard.o \
./ra/fsp/src/bsp/mcu/all/bsp_io.o \
./ra/fsp/src/bsp/mcu/all/bsp_ipc.o \
./ra/fsp/src/bsp/mcu/all/bsp_irq.o \
./ra/fsp/src/bsp/mcu/all/bsp_macl.o \
./ra/fsp/src/bsp/mcu/all/bsp_ospi_b.o \
./ra/fsp/src/bsp/mcu/all/bsp_register_protection.o \
./ra/fsp/src/bsp/mcu/all/bsp_sbrk.o \
./ra/fsp/src/bsp/mcu/all/bsp_sdram.o \
./ra/fsp/src/bsp/mcu/all/bsp_security.o 

MAP += \
RA8P1_Exp_MIPI_Display.map 


# Each subdirectory must supply rules for building sources it contributes
ra/fsp/src/bsp/mcu/all/%.o: ../ra/fsp/src/bsp/mcu/all/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -Os -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -flax-vector-conversions -fshort-enums -fno-unroll-loops -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\bsp" -I"." -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_gen" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\api" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\instances" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\middleware" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\src\\r_drw" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\tes\\dave2d\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\tileview" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\tabview" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\switch" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\spinbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\slider" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\roller" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\objx_templ" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\menu" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\list" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\led" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\keyboard" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\image" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\checkbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\canvas" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\buttonmatrix" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\bar" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\animimage" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\win" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\textarea" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\table" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\spinner" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\span" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\scale" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\property" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\msgbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\lottie" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\line" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\label" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\ime" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\imagebutton" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\gif" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\dropdown" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\chart" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\calendar" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\button" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\arclabel" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\arc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\3dtexture" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\themes" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\stdlib" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\others" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\osal" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\misc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\libs" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\layouts" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\indev" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\font" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\drivers" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\draw" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\display" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\core" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\examples" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\demos" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\src\\rm_lvgl_port" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

