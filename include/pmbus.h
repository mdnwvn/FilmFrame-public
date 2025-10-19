#ifndef PMBUSH
#define PMBUSH
#include "hardware/i2c.h"

#define OPERATION			    0x01
#define ON_OFF_CONF			    0x02
#define CLEAR_FAULTS		    0x03
#define WRITE_PROTECT		    0x10
#define STORE_USER_ALL		    0x15
#define RESTORE_USER_ALL	    0x16
#define CAPABILITY			    0x19
#define SMBALERT_MASK		    0x1B
#define VOUT_MODE			    0x20
#define VOUT_COMMAND		    0x21
#define VOUT_TRIM			    0x22
#define VOUT_MAX			    0x24
#define VOUT_MARGIN_HIGH	    0x25
#define VOUT_MARGIN_LOW		    0x26
#define VOUT_TRANSITION_RATE    0x27
#define VOUT_SCALE_LOOP		    0x29
#define FREQUENCY_SWITCH	    0x33
#define VIN_ON				    0x35
#define VIN_OFF				    0x36
#define INTERLEAVE			    0x37
#define VOUT_OV_FAULT_LIMIT	    0x40
#define VOUT_OV_FAULT_RESPONSE  0x41
#define VOUT_OV_WARN_LIMIT	    0x42
#define VOUT_UV_WARN_LIMIT	    0x43
#define VOUT_UV_FAULT_LIMIT	    0x44
#define VOUT_UV_FAULT_RESPONSE  0x45
#define IOUT_OC_FAULT_LIMIT	    0x46
#define IOUT_OC_FAULT_RESPONSE  0x47
#define IOUT_OC_WARN_LIMIT	    0x4A
#define OT_FAULT_LIMIT		    0x4F
#define OT_FAULT_RESPONSE	    0x50
#define OT_WARN_LIMIT		    0x51
#define VIN_OV_FAULT_LIMIT	    0x55
#define VIN_OV_FAULT_RESPONSE   0x56
#define VIN_UV_WARN_LIMIT	    0x58
#define IIN_OC_WARN_LIMIT	    0x5D
#define POWER_GOOD_ON		    0x5E
#define POWER_GOOD_OFF		    0x5F
#define TON_DELAY			    0x60
#define TON_RISE			    0x61
#define TON_MAX_FAULT_LIMIT	    0x62
#define TON_MAX_FAULT_RESPONSE  0x63
#define TOFF_DELAY			    0x64
#define TOFF_FALL			    0x65
#define TOFF_MAX_WARN_LIMIT	    0x66
#define STATUS_BYTE			    0x78
#define STATUS_WORD			    0x79
#define STATUS_VOUT			    0x7A
#define STATUS_IOUT			    0x7B
#define STATUS_INPUT		    0x7C
#define STATUS_TEMPERATURE	    0x7D
#define STATUS_CML			    0x7E
#define STATUS_MFR_SPECIFIC	    0x80
#define READ_VIN			    0x88
#define READ_IIN			    0x89
#define READ_VOUT			    0x8B
#define READ_IOUT			    0x8C
#define READ_TEMPERATURE	    0x8D
#define READ_DUTY_CYCLE		    0x94
#define READ_POUT			    0x96
#define READ_PIN			    0x97
#define PMBUS_REVISION		    0x98
#define MFR_SERIAL			    0x9E
#define IC_DEVICE_ID		    0xAD
#define MFR_BASEESS		        0xD7
#define MFR_BASEESS_2		    0xE2
#define EEPROM_PASSWORD         0xDB

/*! \brief Read a word from the PM device  at `addr` via the `i2c` peripheral with the given command.
 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param addr 7-bit address of device to write to
 * \param cmnd Command byte to send
 * \param dst Destination word to write extracted data into.
 * \return Number of bytes read, `-1` for a command error, or `-2` for a read error.
 */
int PMReadWord(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint16_t *dst);


/*! \brief Read a byte from the PM device  at `addr` via the `i2c` peripheral with the given command.

 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param addr 7-bit address of device to write to
 * \param cmnd Command byte to send
 * \param dst Destination byte to write extracted data into.
 * \return Number of bytes read, `-1` for a command error, or `-2` for a read error.
 */
int PMReadByte(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint8_t *dst);


/*! \brief Write a word to the PM device at `addr` via the `i2c` peripheral with the given command.
 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param addr 7-bit address of device to write to
 * \param cmnd Command byte to send
 * \param word Destination byte to write into the PM device
 * \return `0` if command and bytes were successfully written, `-1` on a write error.
 */
int PMWriteWord(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint16_t word);


/*! \brief Write a byte to the PM device at `addr` via the `i2c` peripheral with the given command.
 *
 * \param i2c `i2c_inst_t *` I2C instance
 * \param addr 7-bit address of device to write to
 * \param cmnd Command byte to send
 * \param byte Data byte to write to the PM device
 * \return `0` if command and bytes were successfully written, `-1` on a write error.
 */
int PMWriteByte(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint8_t byte);


// Put a command byte to the PM Device to perform an action on it.
int PMPutCommand(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd);



#endif