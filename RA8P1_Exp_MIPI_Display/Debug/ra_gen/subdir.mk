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
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -Os -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -flax-vector-conversions -fshort-enums -fno-unroll-loops -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\bsp" -I"." -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_gen" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\api" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\instances" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\middleware" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

