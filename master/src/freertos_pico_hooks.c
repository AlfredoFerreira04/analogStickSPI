__asm(
    ".global isr_svcall\n"
    ".type isr_svcall, %function\n"
    ".thumb_func\n"
    "isr_svcall:\n"
    "    b vPortSVCHandler\n"
    ".size isr_svcall, .-isr_svcall\n"
    
    ".global isr_pendsv\n"
    ".type isr_pendsv, %function\n"
    ".thumb_func\n"
    "isr_pendsv:\n"
    "    b xPortPendSVHandler\n"
    ".size isr_pendsv, .-isr_pendsv\n"
    
    ".global isr_systick\n"
    ".type isr_systick, %function\n"
    ".thumb_func\n"
    "isr_systick:\n"
    "    b xPortSysTickHandler\n"
    ".size isr_systick, .-isr_systick\n"
);