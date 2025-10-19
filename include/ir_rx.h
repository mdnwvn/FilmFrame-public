#ifndef IRRXH
#define IRRXH

#include "hardware/pio.h"
#include <ir_rx.pio.h>

#define APL_SUFFIX  0x87ee  // Apple remotes send this word in all transmissions 

#define APL_MENU    0x02
#define APL_CENTER  0x2e    // Newer remotes will follow this command with 0x02 for interop with older devices
#define APL_RIGHT   0x03
#define APL_LEFT    0x04
#define APL_UP      0x05
#define APL_DOWN    0x06
#define APL_PPAUSE  0x2f    // Play/Pause; Newer remotes will follow this command with 0x02 for interop with older devices 

// Target State Machine frequency in khz at 100mhz.
static const float ir_sm_freq = 100000;

typedef struct __attribute__ ((packed)) ir_data 
{
    uint16_t    suffix : 16;    // Device Manufacturer suffix (a symptom of bit packing is that the bytes are actually swapped in here)
    uint8_t     parity : 1,     // Odd parity bit over the command and device id bits
                command : 7,    //
                device_id;      // 8 bit device id
} ir_data_t;

/*! \brief Initialize the IR reciever pio program
 *
 * \param pio PIO hardware instance to use
 * \param sm State Machine the program is assigned to.
 * \param offset Memory offset of the PIO program
 * \param pin Pin that the IR Reciever is attached to
 * \param div Clock divider
 * \param handle 
 */
void ir_rx_program_init(PIO pio, uint sm, uint offset, uint pin, float div, irq_handler_t handle);

/*! \brief Parses the Apple IR code into the provided struct and returns the parity check result
 *
 * \param res Address of the resulting struct to store the code into.
 * \param code IR code to parse into the provided struct
 *  \return `True` for successful parity check, `False` for failed parity.
 */
bool ir_decoder(ir_data_t *res, uint32_t code);

#endif