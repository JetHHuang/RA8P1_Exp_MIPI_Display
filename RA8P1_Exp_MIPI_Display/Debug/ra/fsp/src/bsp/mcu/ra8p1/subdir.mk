################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/fsp/src/bsp/mcu/ra8p1/bsp_linker.c 

C_DEPS += \
./ra/fsp/src/bsp/mcu/ra8p1/bsp_linker.d 

CREF += \
RA8P1_Exp_MIPI_Display.cref 

OBJS += \
./ra/fsp/src/bsp/mcu/ra8p1/bsp_linker.o 

MAP += \
RA8P1_Exp_MIPI_Display.map 


# Each subdirectory must supply rules for building sources it contributes
ra/fsp/src/bsp/mcu/ra8p1/%.o: ../ra/fsp/src/bsp/mcu/ra8p1/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -Os -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -flax-vector-conversions -fshort-enums -fno-unroll-loops -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\bsp" -I"." -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_gen" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\src" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\api" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\fsp\\inc\\instances" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\lvgl\\lvgl" -I"C:\\e2studio\\workspace_2610\\RA8P1_Exp_MIPI_Display\\ra_cfg\\fsp_cfg\\middleware" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

