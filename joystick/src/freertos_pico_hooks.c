// FreeRTOS handlers (implemented in port.c)
extern void xPortPendSVHandler(void);
extern void xPortSysTickHandler(void);
extern void vPortSVCHandler(void);

// Pico-SDK interrupt vector wrappers
void isr_pendsv(void) {
    xPortPendSVHandler();
}

void isr_systick(void) {
    xPortSysTickHandler();
}

void isr_svcall(void) {
    vPortSVCHandler();
}