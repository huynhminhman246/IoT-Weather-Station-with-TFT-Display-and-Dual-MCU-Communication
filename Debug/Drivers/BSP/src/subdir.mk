################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP/src/HCM.c \
../Drivers/BSP/src/HaNoipic.c \
../Drivers/BSP/src/Incon.c \
../Drivers/BSP/src/London.c \
../Drivers/BSP/src/Mel.c \
../Drivers/BSP/src/STLogo.c \
../Drivers/BSP/src/calibrate.c \
../Drivers/BSP/src/font12.c \
../Drivers/BSP/src/font16.c \
../Drivers/BSP/src/font20.c \
../Drivers/BSP/src/font24.c \
../Drivers/BSP/src/font8.c \
../Drivers/BSP/src/ili9341.c \
../Drivers/BSP/src/touch.c 

OBJS += \
./Drivers/BSP/src/HCM.o \
./Drivers/BSP/src/HaNoipic.o \
./Drivers/BSP/src/Incon.o \
./Drivers/BSP/src/London.o \
./Drivers/BSP/src/Mel.o \
./Drivers/BSP/src/STLogo.o \
./Drivers/BSP/src/calibrate.o \
./Drivers/BSP/src/font12.o \
./Drivers/BSP/src/font16.o \
./Drivers/BSP/src/font20.o \
./Drivers/BSP/src/font24.o \
./Drivers/BSP/src/font8.o \
./Drivers/BSP/src/ili9341.o \
./Drivers/BSP/src/touch.o 

C_DEPS += \
./Drivers/BSP/src/HCM.d \
./Drivers/BSP/src/HaNoipic.d \
./Drivers/BSP/src/Incon.d \
./Drivers/BSP/src/London.d \
./Drivers/BSP/src/Mel.d \
./Drivers/BSP/src/STLogo.d \
./Drivers/BSP/src/calibrate.d \
./Drivers/BSP/src/font12.d \
./Drivers/BSP/src/font16.d \
./Drivers/BSP/src/font20.d \
./Drivers/BSP/src/font24.d \
./Drivers/BSP/src/font8.d \
./Drivers/BSP/src/ili9341.d \
./Drivers/BSP/src/touch.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/src/%.o Drivers/BSP/src/%.su Drivers/BSP/src/%.cyclo: ../Drivers/BSP/src/%.c Drivers/BSP/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -IC:/Users/huynh/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.1/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -IC:/Users/huynh/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.1/Drivers/CMSIS/Device/ST/STM32F4xx/Include -IC:/Users/huynh/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.1/Drivers/CMSIS/Include -I"C:/Users/huynh/HK1 2024-2025/TKHTN/DoAn/BSP/Components" -I../Core/Inc -I"C:/Users/huynh/HK1 2024-2025/TKHTN/DoAn/BSP/Components/src" -I"C:/Users/huynh/HK1 2024-2025/TKHTN/DoAn/BSP/Components/inc" -I"C:/Users/huynh/HK1 2024-2025/TKHTN/DoAn/BSP/Components/ILI9341_LIGHT/inc" -I"C:/Users/huynh/HK1 2024-2025/TKHTN/DoAn/BSP/Components/ILI9341_LIGHT/src" -I"C:/Users/huynh/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.1/Drivers/STM32F4xx_HAL_Driver/Inc" -IC:/Users/huynh/STM32Cube/Repository/STM32Cube_FW_F4_V1.28.1/Drivers/STM32F4xx_HAL_Driver/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-src

clean-Drivers-2f-BSP-2f-src:
	-$(RM) ./Drivers/BSP/src/HCM.cyclo ./Drivers/BSP/src/HCM.d ./Drivers/BSP/src/HCM.o ./Drivers/BSP/src/HCM.su ./Drivers/BSP/src/HaNoipic.cyclo ./Drivers/BSP/src/HaNoipic.d ./Drivers/BSP/src/HaNoipic.o ./Drivers/BSP/src/HaNoipic.su ./Drivers/BSP/src/Incon.cyclo ./Drivers/BSP/src/Incon.d ./Drivers/BSP/src/Incon.o ./Drivers/BSP/src/Incon.su ./Drivers/BSP/src/London.cyclo ./Drivers/BSP/src/London.d ./Drivers/BSP/src/London.o ./Drivers/BSP/src/London.su ./Drivers/BSP/src/Mel.cyclo ./Drivers/BSP/src/Mel.d ./Drivers/BSP/src/Mel.o ./Drivers/BSP/src/Mel.su ./Drivers/BSP/src/STLogo.cyclo ./Drivers/BSP/src/STLogo.d ./Drivers/BSP/src/STLogo.o ./Drivers/BSP/src/STLogo.su ./Drivers/BSP/src/calibrate.cyclo ./Drivers/BSP/src/calibrate.d ./Drivers/BSP/src/calibrate.o ./Drivers/BSP/src/calibrate.su ./Drivers/BSP/src/font12.cyclo ./Drivers/BSP/src/font12.d ./Drivers/BSP/src/font12.o ./Drivers/BSP/src/font12.su ./Drivers/BSP/src/font16.cyclo ./Drivers/BSP/src/font16.d ./Drivers/BSP/src/font16.o ./Drivers/BSP/src/font16.su ./Drivers/BSP/src/font20.cyclo ./Drivers/BSP/src/font20.d ./Drivers/BSP/src/font20.o ./Drivers/BSP/src/font20.su ./Drivers/BSP/src/font24.cyclo ./Drivers/BSP/src/font24.d ./Drivers/BSP/src/font24.o ./Drivers/BSP/src/font24.su ./Drivers/BSP/src/font8.cyclo ./Drivers/BSP/src/font8.d ./Drivers/BSP/src/font8.o ./Drivers/BSP/src/font8.su ./Drivers/BSP/src/ili9341.cyclo ./Drivers/BSP/src/ili9341.d ./Drivers/BSP/src/ili9341.o ./Drivers/BSP/src/ili9341.su ./Drivers/BSP/src/touch.cyclo ./Drivers/BSP/src/touch.d ./Drivers/BSP/src/touch.o ./Drivers/BSP/src/touch.su

.PHONY: clean-Drivers-2f-BSP-2f-src

