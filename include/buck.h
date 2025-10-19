#ifndef BUCKH
#define BUCKH

#include "hardware/i2c.h"

#define BUCK1ADDR 0x10 // Buck 1 responds to address 0x10
#define BUCK2ADDR 0x20 // Buck 2 responds to address 0x20

#define BUCK1EN 6 // Buck 1's enable pin is controlled via GPIO 6
#define BUCK2EN 7 // Buck 2's enable pin is controlled via GPIO 7

#define MINVOUT 2.55 * (4 * 1000 / 1.953) // [Target LED forward voltage] * ([LEDs per string] * [1000mV] / [SiC45x V step size])
#define MAXVOUT 2.70 * (4 * 1000 / 1.953) // [Target LED forward voltage] * ([LEDs per string] * [1000mV] / [SiC45x V step size])

/*! \brief Initialize the buck converter with the appropriate settings
 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param buck Buck converter ADDRESS to initialize
 * \param buckEnControl Control GPIO pin to sink the EN signal to ground via external transistor
 */
void initBuck(i2c_inst_t *i2c, uint8_t buck, int buckEnControl);

/*! \brief Initialize the buck converter with the appropriate settings
 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param buck Buck converter ADDRESS to print the basic info of.
 */
void printBasicInfo(i2c_inst_t *i2c, uint8_t buck);
#endif  