################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/buzzer.c \
../Core/Src/debug_log.c \
../Core/Src/dht11.c \
../Core/Src/flame.c \
../Core/Src/freertos.c \
../Core/Src/ldr.c \
../Core/Src/main.c \
../Core/Src/max30102.c \
../Core/Src/pir.c \
../Core/Src/sound.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/system_state.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/task_buzzer.c \
../Core/Src/task_dht11.c \
../Core/Src/task_esp32.c \
../Core/Src/task_flame.c \
../Core/Src/task_ldr.c \
../Core/Src/task_max30102.c \
../Core/Src/task_pir.c \
../Core/Src/task_sound.c 

OBJS += \
./Core/Src/buzzer.o \
./Core/Src/debug_log.o \
./Core/Src/dht11.o \
./Core/Src/flame.o \
./Core/Src/freertos.o \
./Core/Src/ldr.o \
./Core/Src/main.o \
./Core/Src/max30102.o \
./Core/Src/pir.o \
./Core/Src/sound.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/system_state.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/task_buzzer.o \
./Core/Src/task_dht11.o \
./Core/Src/task_esp32.o \
./Core/Src/task_flame.o \
./Core/Src/task_ldr.o \
./Core/Src/task_max30102.o \
./Core/Src/task_pir.o \
./Core/Src/task_sound.o 

C_DEPS += \
./Core/Src/buzzer.d \
./Core/Src/debug_log.d \
./Core/Src/dht11.d \
./Core/Src/flame.d \
./Core/Src/freertos.d \
./Core/Src/ldr.d \
./Core/Src/main.d \
./Core/Src/max30102.d \
./Core/Src/pir.d \
./Core/Src/sound.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/system_state.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/task_buzzer.d \
./Core/Src/task_dht11.d \
./Core/Src/task_esp32.d \
./Core/Src/task_flame.d \
./Core/Src/task_ldr.d \
./Core/Src/task_max30102.d \
./Core/Src/task_pir.d \
./Core/Src/task_sound.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/buzzer.cyclo ./Core/Src/buzzer.d ./Core/Src/buzzer.o ./Core/Src/buzzer.su ./Core/Src/debug_log.cyclo ./Core/Src/debug_log.d ./Core/Src/debug_log.o ./Core/Src/debug_log.su ./Core/Src/dht11.cyclo ./Core/Src/dht11.d ./Core/Src/dht11.o ./Core/Src/dht11.su ./Core/Src/flame.cyclo ./Core/Src/flame.d ./Core/Src/flame.o ./Core/Src/flame.su ./Core/Src/freertos.cyclo ./Core/Src/freertos.d ./Core/Src/freertos.o ./Core/Src/freertos.su ./Core/Src/ldr.cyclo ./Core/Src/ldr.d ./Core/Src/ldr.o ./Core/Src/ldr.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/max30102.cyclo ./Core/Src/max30102.d ./Core/Src/max30102.o ./Core/Src/max30102.su ./Core/Src/pir.cyclo ./Core/Src/pir.d ./Core/Src/pir.o ./Core/Src/pir.su ./Core/Src/sound.cyclo ./Core/Src/sound.d ./Core/Src/sound.o ./Core/Src/sound.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/system_state.cyclo ./Core/Src/system_state.d ./Core/Src/system_state.o ./Core/Src/system_state.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/task_buzzer.cyclo ./Core/Src/task_buzzer.d ./Core/Src/task_buzzer.o ./Core/Src/task_buzzer.su ./Core/Src/task_dht11.cyclo ./Core/Src/task_dht11.d ./Core/Src/task_dht11.o ./Core/Src/task_dht11.su ./Core/Src/task_esp32.cyclo ./Core/Src/task_esp32.d ./Core/Src/task_esp32.o ./Core/Src/task_esp32.su ./Core/Src/task_flame.cyclo ./Core/Src/task_flame.d ./Core/Src/task_flame.o ./Core/Src/task_flame.su ./Core/Src/task_ldr.cyclo ./Core/Src/task_ldr.d ./Core/Src/task_ldr.o ./Core/Src/task_ldr.su ./Core/Src/task_max30102.cyclo ./Core/Src/task_max30102.d ./Core/Src/task_max30102.o ./Core/Src/task_max30102.su ./Core/Src/task_pir.cyclo ./Core/Src/task_pir.d ./Core/Src/task_pir.o ./Core/Src/task_pir.su ./Core/Src/task_sound.cyclo ./Core/Src/task_sound.d ./Core/Src/task_sound.o ./Core/Src/task_sound.su

.PHONY: clean-Core-2f-Src

