#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "FreeRTOS.h"
#include "task.h"

#define SPI_PORT    spi0
#define PIN_MISO    16
#define PIN_CS      17
#define PIN_SCK     18
#define PIN_MOSI    19

struct joystick_vals {
    uint8_t vX;
    uint8_t vY;
};

void xMasterRequestTask(void* pvParameters) {
    TickType_t xLastWakeTime;
    struct joystick_vals received_data;
    uint8_t dummy_data[2] = {0, 0}; 
    
    // Initialize SPI
    spi_init(SPI_PORT, 115200);
    spi_set_format(SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
    // Manual CS control
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);
    
    xLastWakeTime = xTaskGetTickCount();
    
    for(;;) {
        gpio_put(PIN_CS, 0);
        
        // Small delay for slave (busy wait, FreeRTOS-safe)
        for(volatile int i = 0; i < 100; i++);
        
        spi_write_read_blocking(SPI_PORT, dummy_data, 
                                (uint8_t*)&received_data, 
                                sizeof(struct joystick_vals));
        
        gpio_put(PIN_CS, 1);
        
        printf("Joystick - X: %3d, Y: %3d\n", received_data.vX, received_data.vY);
        
        // FreeRTOS delay (not sleep_ms!)
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
    }
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);
    
    while(1) {
        gpio_put(25, 1);
        for(volatile int i = 0; i < 100000; i++);
        gpio_put(25, 0);
        for(volatile int i = 0; i < 100000; i++);
    }
}

void vApplicationMallocFailedHook(void) {
    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);
    gpio_put(25, 1);
    while(1);
}

int main() {
    stdio_init_all();
    
    // Create task: 384 words = 1.5KB stack
    BaseType_t result = xTaskCreate(
        xMasterRequestTask,
        "MasterTask",
        384,        // Stack size in WORDS (not bytes!)
        NULL,
        2,
        NULL
    );
    
    if(result != pdPASS) {
        // Failed to create task (out of heap)
        while(1) tight_loop_contents();
    }
    
    vTaskStartScheduler();
    
    // Should never reach here
    while(1);
}