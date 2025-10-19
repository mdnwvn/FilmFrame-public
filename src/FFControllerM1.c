#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "hardware/i2c.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"

#include <pmbus.h>
#include <buck.h>
#include <ir_rx.h>

#define CLOCKSPEED 200000 // Target MCU clock speed in kHz to 200MHZ
#define IRINPUTPIN 8

uint16_t vStep = (MAXVOUT - MINVOUT) / 5; // Voltage step size
uint8_t last_command; // The last command that was succcessfully run.
queue_t command_queue; // Commmand queue to store requested commands for processing.

// It's an IRQ handler. 
void ir_irq_handler();

// Toggle the Enable mosfet for a buck converter
void ff_toggle(uint buck);

// Change the brightness in the given direction. True for higher, false for lower.
// Will do nothing after reaching or exceeding the limit.
void ff_brightness(bool dir);

int main()
{
    // Enable UART so we can print status output
    stdio_init_all();

    bool couldSetClockSpeed = set_sys_clock_khz(CLOCKSPEED, true);
    if (couldSetClockSpeed)
    {
        gpio_init(PICO_DEFAULT_LED_PIN);
        gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
        gpio_put(PICO_DEFAULT_LED_PIN, 1);
    }

    // This example will use I2C0 on the default SDA and SCL pins (GP4, GP5 on a Pico)
    i2c_init(i2c_default, 100 * 1000);
    gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);

    // Enable the enable control pins for the buck converters
    gpio_init(BUCK1EN);
    gpio_init(BUCK2EN);
    gpio_set_dir(BUCK1EN, GPIO_OUT);
    gpio_set_dir(BUCK2EN, GPIO_OUT);
    gpio_put(BUCK1EN, 0);
    gpio_put(BUCK2EN, 0);

    // Choose PIO instance (0 or 1)
    PIO pio = pio0;

    // Get first free state machine in PIO 0
    uint sm = pio_claim_unused_sm(pio, true);

    // Add PIO program to PIO instruction memory. SDK will find location and
    // return with the memory offset of the program.
    uint offset = pio_add_program(pio, &ir_rx_program);

    // Calculate the PIO clock divider
    float div = (float)clock_get_hz(clk_sys) / ir_sm_freq;

    // initialize the command queue
    queue_init(&command_queue, 1, 10);

    // Initialize the program using the helper function in our .pio file
    ir_rx_program_init(pio, sm, offset, IRINPUTPIN, div, ir_irq_handler);

    // Give the buck converter some time to start up so we arent yelling into the void trying to
    // initialize it. Realistically, checking the address repeatedly until it acknowledges
    // would be a more reliable method of ensuring it's online before configuring it.
    sleep_ms(1000);

    initBuck(i2c_default, BUCK1ADDR, BUCK1EN);

    // Start the buck converter on the lowest brightness.
    PMWriteWord(i2c_default, BUCK1ADDR, VOUT_COMMAND, MINVOUT);

    while (1)
    {
        // Technically, this should should be a [while(queue has items)] loop rather than only 
        // checking once per main program loop, but its highly unlikely for the user to manage 
        // to input more than a single command in the time this takes to run so there's no practical
        // difference
        if (!queue_is_empty(&command_queue)) {
            uint8_t command;
            if (queue_try_remove(&command_queue, &command)){
                switch (command)
                {
                case APL_CENTER:
                    last_command = APL_CENTER;  
                    ff_toggle(BUCK1EN);
                    break;
                case APL_UP:
                    last_command = APL_UP;
                    ff_brightness(true);
                    break;
                case APL_DOWN:
                    last_command = APL_DOWN;
                     ff_brightness(false);
                    break;
    
                // Do nothing on an unrecognized command.
                default:
                    break;
                }
            }
            
        }
    }

    return 0;
}

void ir_irq_handler()
{
    if (pio_interrupt_get(pio0, 0))
    {
        pio_interrupt_clear(pio0, 0);
        uint32_t code = pio_sm_get(pio0, 0);

        ir_data_t data;
        bool res = ir_decoder(&data, code);
        uint8_t temp = data.command;
        if (res)
        {
            queue_try_add(&command_queue, &temp);
        }
        else
        {
            printf("Bad Command: %x\n", code);
        }
        
    }
}

inline void ff_toggle(uint buck)
{
    gpio_xor_mask(0x00000001 << buck);
}

void ff_brightness(bool dir)
{
    uint16_t vout_cmnd;
    int vout_res = PMReadWord(i2c_default, BUCK1ADDR, VOUT_COMMAND, &vout_cmnd);
    if (vout_res == 2) // We should get a two byte response from the buck converter
    {
        if (dir) // Increase brightness
        {
            if (vout_cmnd >= MAXVOUT) {return;} // Do nothing if were at or already exceeding the max target brightness
            uint16_t target = vout_cmnd + vStep >= MAXVOUT ? MAXVOUT : vout_cmnd + vStep;
            PMWriteWord(i2c_default, BUCK1ADDR, VOUT_COMMAND, target);
        }
        else // Decrease brightness
        {
            if (vout_cmnd <= MINVOUT) {return;} // Do nothing if were at or already below the minimum target brightness
            uint16_t target = vout_cmnd - vStep <= MINVOUT ? MINVOUT : vout_cmnd - vStep;
            PMWriteWord(i2c_default, BUCK1ADDR, VOUT_COMMAND, target);
        }
    }
    else
    {
        printf("Error changing brightness.\n");
    }
}
