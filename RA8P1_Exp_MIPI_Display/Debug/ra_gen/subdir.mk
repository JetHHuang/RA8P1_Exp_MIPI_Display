################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra_gen/common_data.c \
../ra_gen/hal_data.c \
../ra_gen/main.c \
../ra_gen/pin_data.c \
../ra_gen/vector_data.c 

C_DEPS += \
./ra_gen/common_data.d \
./ra_gen/hal_data.d \
./ra_gen/main.d \
./ra_gen/pin_data.d \
./ra_gen/vector_data.d 

CREF += \
RA8P1_Exp_MIPI_Display.cref 

OBJS += \
./ra_gen/common_data.o \
./ra_gen/hal_data.o \
./ra_gen/main.o \
./ra_gen/pin_data.o \
./ra_gen/vector_data.o 

MAP += \
RA8P1_Exp_MIPI_Display.map 


# Each subdirectory must supply rules for building sources it contributes
ra_gen/%.o: ../ra_gen/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -Os -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -flax-vector-conversions -fshort-enums -fno-unroll-loops -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\bsp" -I"." -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_gen" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\api" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\instances" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\middleware" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\src\\r_drw" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\tes\\dave2d\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\tileview" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\tabview" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\switch" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\spinbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\slider" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\roller" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\objx_templ" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\menu" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\list" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\led" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\keyboard" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\image" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\checkbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\canvas" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\buttonmatrix" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\bar" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\animimage" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\win" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\textarea" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\table" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\spinner" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\span" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\scale" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\property" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\msgbox" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\lottie" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\line" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\label" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\ime" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\imagebutton" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\gif" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\dropdown" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\chart" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\calendar" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\button" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\arclabel" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\arc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\widgets\\3dtexture" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\themes" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\stdlib" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\others" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\osal" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\misc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\libs" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\layouts" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\indev" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\font" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\drivers" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\draw" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\display" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src\\core" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\examples" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl\\demos" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\src\\rm_lvgl_port" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

