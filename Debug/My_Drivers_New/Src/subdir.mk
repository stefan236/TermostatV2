################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../My_Drivers_New/Src/my_I2C.c \
../My_Drivers_New/Src/my_adc.c \
../My_Drivers_New/Src/my_gpio.c \
../My_Drivers_New/Src/my_pwm.c \
../My_Drivers_New/Src/my_sys_clock.c \
../My_Drivers_New/Src/my_tim1.c \
../My_Drivers_New/Src/my_uart.c 

OBJS += \
./My_Drivers_New/Src/my_I2C.o \
./My_Drivers_New/Src/my_adc.o \
./My_Drivers_New/Src/my_gpio.o \
./My_Drivers_New/Src/my_pwm.o \
./My_Drivers_New/Src/my_sys_clock.o \
./My_Drivers_New/Src/my_tim1.o \
./My_Drivers_New/Src/my_uart.o 

C_DEPS += \
./My_Drivers_New/Src/my_I2C.d \
./My_Drivers_New/Src/my_adc.d \
./My_Drivers_New/Src/my_gpio.d \
./My_Drivers_New/Src/my_pwm.d \
./My_Drivers_New/Src/my_sys_clock.d \
./My_Drivers_New/Src/my_tim1.d \
./My_Drivers_New/Src/my_uart.d 


# Each subdirectory must supply rules for building sources it contributes
My_Drivers_New/Src/%.o My_Drivers_New/Src/%.su My_Drivers_New/Src/%.cyclo: ../My_Drivers_New/Src/%.c My_Drivers_New/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xE -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I"C:/Siemens_Internship/TermostatV2/My_Drivers_New/Inc" -I../My_Drivers/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-My_Drivers_New-2f-Src

clean-My_Drivers_New-2f-Src:
	-$(RM) ./My_Drivers_New/Src/my_I2C.cyclo ./My_Drivers_New/Src/my_I2C.d ./My_Drivers_New/Src/my_I2C.o ./My_Drivers_New/Src/my_I2C.su ./My_Drivers_New/Src/my_adc.cyclo ./My_Drivers_New/Src/my_adc.d ./My_Drivers_New/Src/my_adc.o ./My_Drivers_New/Src/my_adc.su ./My_Drivers_New/Src/my_gpio.cyclo ./My_Drivers_New/Src/my_gpio.d ./My_Drivers_New/Src/my_gpio.o ./My_Drivers_New/Src/my_gpio.su ./My_Drivers_New/Src/my_pwm.cyclo ./My_Drivers_New/Src/my_pwm.d ./My_Drivers_New/Src/my_pwm.o ./My_Drivers_New/Src/my_pwm.su ./My_Drivers_New/Src/my_sys_clock.cyclo ./My_Drivers_New/Src/my_sys_clock.d ./My_Drivers_New/Src/my_sys_clock.o ./My_Drivers_New/Src/my_sys_clock.su ./My_Drivers_New/Src/my_tim1.cyclo ./My_Drivers_New/Src/my_tim1.d ./My_Drivers_New/Src/my_tim1.o ./My_Drivers_New/Src/my_tim1.su ./My_Drivers_New/Src/my_uart.cyclo ./My_Drivers_New/Src/my_uart.d ./My_Drivers_New/Src/my_uart.o ./My_Drivers_New/Src/my_uart.su

.PHONY: clean-My_Drivers_New-2f-Src

