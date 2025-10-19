#include <ir_rx.h>
#include <ir_rx.pio.h>
#include "hardware/pio.h"

void ir_rx_program_init(PIO pio, uint sm, uint offset, uint pin, float div, irq_handler_t handler) {
    pio_gpio_init(pio0, pin);
    gpio_pull_up(pin);

    pio_sm_config c = ir_rx_program_get_default_config(offset);

    sm_config_set_clkdiv(&c, div);
    
    sm_config_set_in_pins(&c, pin);
    sm_config_set_in_shift(&c, true, false,32);
    sm_config_set_jmp_pin(&c, pin);

    pio_set_irq0_source_enabled(pio, pis_interrupt0, true);
    irq_add_shared_handler(PIO0_IRQ_0, handler, PICO_SHARED_IRQ_HANDLER_DEFAULT_ORDER_PRIORITY);
    irq_set_enabled(PIO0_IRQ_0, true);

    // Start running our PIO program in the state machine
    pio_sm_init(pio, sm, offset,  & c);
    pio_sm_set_enabled(pio, sm, true);
}

bool ir_decoder(ir_data_t *res, uint32_t code) {
    *res = *((ir_data_t *) (&code));
    if (res->suffix != APL_SUFFIX) return false;
    int parity = __builtin_popcount(res->command) + __builtin_popcount(res->device_id) + res->parity;
    return (parity % 2 == 1);
}
