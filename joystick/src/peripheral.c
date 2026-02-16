#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/adc.h"
#include "FreeRTOS.h"
#include "task.h"

#define SPI_PORT    spi1
#define SPI1_IRQ    19

#define PIN_MISO    16
#define PIN_CS      17
#define PIN_SCK     18
#define PIN_MOSI    19

#define PIN_VRX     27 // ADC 1
#define PIN_VRY     26 // ADC 0

//SemaphoreHandle_t xSemaphore;

struct joystick_vals {
    uint8_t vX;
    uint8_t vY;
};

/*void spi_interrupt_unblock(void){
    xSemaphoreGive(xSemaphore);
}*/

void xSlaveProvideTask(void* pvParameters) {
    struct joystick_vals current_joy;

    // 1. Setup SPI as Slave
    spi_init(SPI_PORT, 115200);
    spi_set_slave(SPI_PORT, true);
    
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(PIN_CS,   GPIO_FUNC_SPI);


    for(;;) {

        //xSemaphoreTake(xSemaphore);
        
        // 2. Read Joystick
        adc_select_input(0); // Pin 26
        current_joy.vY = (uint8_t) adc_read();
        adc_select_input(1); // Pin 27
        current_joy.vX = (uint8_t) adc_read();

        spi_write_blocking(SPI_PORT, &current_joy, sizeof(struct joystick_vals));

        

    }
}

int main() {

    //xSemaphore = xSemaphoreCreateBinary();

    stdio_init_all();
    adc_init();
    adc_gpio_init(PIN_VRX);
    adc_gpio_init(PIN_VRY);

    //irq_set_exclusive_handler(SPI1_IRQ, spi_interrupt_unblock);

    xTaskCreate(xSlaveProvideTask, "SlaveTask", 2048, NULL, 2, NULL);
    vTaskStartScheduler();
}