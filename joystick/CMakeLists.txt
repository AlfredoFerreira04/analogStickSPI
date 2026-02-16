cmake_minimum_required(VERSION 3.19)
include(pico_sdk_import.cmake)
project(blink C CXX ASM)
pico_sdk_init()

add_executable(blink
    src/peripheral.c
    src/freertos_pico_hooks.c
)

pico_enable_stdio_usb(blink 1)
pico_enable_stdio_uart(blink 0)

# FreeRTOS library
FILE(GLOB FreeRTOS_src "/home/alfredo/Repositories/FreeRTOS-Kernel/*.c")
add_library(FreeRTOS STATIC
    ${FreeRTOS_src}
    /home/alfredo/Repositories/FreeRTOS-Kernel/portable/GCC/ARM_CM0/port.c
    /home/alfredo/Repositories/FreeRTOS-Kernel/portable/MemMang/heap_4.c
)

# DON'T set it as assembly - portasm.c is C code with inline asm

target_include_directories(FreeRTOS PUBLIC
    /home/alfredo/Repositories/FreeRTOS-Kernel/include
    /home/alfredo/Repositories/FreeRTOS-Kernel/portable/GCC/ARM_CM0
    include/ 
)

# Add compiler flags to properly handle the port
target_compile_options(FreeRTOS PRIVATE
    -mthumb
    -mcpu=cortex-m0plus
)

target_link_libraries(blink 
    pico_stdlib 
    hardware_gpio
    hardware_adc
    hardware_spi
    FreeRTOS
)

target_link_options(blink PRIVATE 
    "LINKER:--undefined=vPortSVCHandler"
    "LINKER:--undefined=xPortPendSVHandler"
    "LINKER:--undefined=xPortSysTickHandler"
)

pico_add_extra_outputs(blink)