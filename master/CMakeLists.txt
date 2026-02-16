cmake_minimum_required(VERSION 3.19)
include(pico_sdk_import.cmake)
project(blink C CXX ASM)
pico_sdk_init()

add_executable(blink
    src/controller.c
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

target_include_directories(FreeRTOS PUBLIC
    /home/alfredo/Repositories/FreeRTOS-Kernel/include
    /home/alfredo/Repositories/FreeRTOS-Kernel/portable/GCC/ARM_CM0
    include/ 
)

target_link_libraries(blink 
    pico_stdlib 
    hardware_spi
    FreeRTOS
)

pico_add_extra_outputs(blink)