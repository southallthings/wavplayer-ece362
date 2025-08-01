################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../src/micro_wait.s 

C_SRCS += \
../src/DMATransfer.c \
../src/PlaySong.c \
../src/choice.c \
../src/ff.c \
../src/lcd_init.c \
../src/main.c \
../src/sdmm.c \
../src/spi_sd.c \
../src/syscalls.c \
../src/system_stm32f0xx.c \
../src/waveParse.c 

OBJS += \
./src/DMATransfer.o \
./src/PlaySong.o \
./src/choice.o \
./src/ff.o \
./src/lcd_init.o \
./src/main.o \
./src/micro_wait.o \
./src/sdmm.o \
./src/spi_sd.o \
./src/syscalls.o \
./src/system_stm32f0xx.o \
./src/waveParse.o 

C_DEPS += \
./src/DMATransfer.d \
./src/PlaySong.d \
./src/choice.d \
./src/ff.d \
./src/lcd_init.d \
./src/main.d \
./src/sdmm.d \
./src/spi_sd.d \
./src/syscalls.d \
./src/system_stm32f0xx.d \
./src/waveParse.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Compiler'
	@echo $(PWD)
	arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -mfloat-abi=soft -DSTM32 -DSTM32F0 -DSTM32F051R8Tx -DSTM32F0DISCOVERY -DDEBUG -DSTM32F051 -DUSE_STDPERIPH_DRIVER -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/Utilities" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/StdPeriph_Driver/inc" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/inc" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/CMSIS/device" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/CMSIS/core" -O0 -g3 -Wall -fmessage-length=0 -ffunction-sections -c -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

src/%.o: ../src/%.s
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Assembler'
	@echo $(PWD)
	arm-none-eabi-as -mcpu=cortex-m0 -mthumb -mfloat-abi=soft -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/Utilities" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/StdPeriph_Driver/inc" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/inc" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/CMSIS/device" -I"//MYHOME.ITAP.PURDUE.EDU/myhome/harri613/ecn.data/Desktop/SDCardPlayer/CMSIS/core" -g -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


