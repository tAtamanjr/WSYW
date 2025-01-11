################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Lib/ST7789/fonts.c \
../Core/Lib/ST7789/st7789.c 

OBJS += \
./Core/Lib/ST7789/fonts.o \
./Core/Lib/ST7789/st7789.o 

C_DEPS += \
./Core/Lib/ST7789/fonts.d \
./Core/Lib/ST7789/st7789.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Lib/ST7789/%.o Core/Lib/ST7789/%.su Core/Lib/ST7789/%.cyclo: ../Core/Lib/ST7789/%.c Core/Lib/ST7789/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Core/Lib -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Lib-2f-ST7789

clean-Core-2f-Lib-2f-ST7789:
	-$(RM) ./Core/Lib/ST7789/fonts.cyclo ./Core/Lib/ST7789/fonts.d ./Core/Lib/ST7789/fonts.o ./Core/Lib/ST7789/fonts.su ./Core/Lib/ST7789/st7789.cyclo ./Core/Lib/ST7789/st7789.d ./Core/Lib/ST7789/st7789.o ./Core/Lib/ST7789/st7789.su

.PHONY: clean-Core-2f-Lib-2f-ST7789

