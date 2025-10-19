#include "pico/stdlib.h"

#include <stdio.h>
#include <buck.h>
#include <pmbus.h>

void initBuck(i2c_inst_t *i2c, uint8_t buck, int buckEn)
{
    // Sink the ENABLE pin to ground via the external mosfet
    // by bringing the disable pin high.
    gpio_put(buckEn, 1);
    sleep_ms(250);

    int setWordRes;

    // Set the output sense range to the 5-12V range.
    setWordRes = PMWriteWord(i2c, buck, VOUT_SCALE_LOOP, 0xe801);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING VOUT_SCALE_LOOP: %d\n", setWordRes);
    }

    // Set the max output voltage to (6000 * 1.953) volts
    setWordRes = PMWriteWord(i2c, buck, VOUT_MAX, 6000);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING VOUT_MAX: %d\n", setWordRes);
    }

    // Set the output voltage fault threshould to (5900 * 1.953) volts
    setWordRes = PMWriteWord(i2c, buck, VOUT_OV_FAULT_LIMIT, 5900);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING VOUT_OV_FAULT_LIMIT: %d\n", setWordRes);
    }

    // Set the output voltage warning threshold to (5900 * 1.953) volts
    setWordRes = PMWriteWord(i2c, buck, VOUT_OV_WARN_LIMIT, 5800);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING VOUT_OV_WARN_LIMIT: %d\n", setWordRes);
    }

    setWordRes = PMWriteWord(i2c, buck, FREQUENCY_SWITCH, 1500);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING FREQUENCY_SWITCH: %d\n", setWordRes);
    }

    // Set the Input OVP max to 22.5 volts (45/2)
    setWordRes = PMWriteWord(i2c, buck, VIN_OV_FAULT_LIMIT, 0b1111100000101101);
    if (setWordRes != 0)
    {
        printf("ERROR SETTING VIN_OV_FAULT_LIMIT: %d\n", setWordRes);
    }

    // Clear any faults we might have acrued before configuring it
    PMPutCommand(i2c, buck, CLEAR_FAULTS);

    // Release the ENABLE pin on the buck converter by releasing the
    // external mosfet.
    sleep_ms(250);
    gpio_put(buckEn, 0);
}

void printBasicInfo(i2c_inst_t *i2c, uint8_t buck)
{
    uint16_t data1;
    int readres1 = PMReadWord(i2c, buck, 0x40, &data1);
    if (readres1 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("VOUT_OV_FAULT_LIMIT: %u\n", data1);
    }

    uint16_t data2;
    int readres2 = PMReadWord(i2c, buck, VOUT_COMMAND, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("VOUT_COMMAND: %u\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, VOUT_MAX, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("VOUT MAX: %u\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, VOUT_OV_WARN_LIMIT, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("VOUT_OV_WARN_LIMIT: %u\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, STATUS_WORD, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("STATUS_WORD: %x\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, READ_VOUT, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("READ_VOUT: %u\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, VOUT_SCALE_LOOP, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("VOUT_SCALE_LOOP: %x\n", data2);
    }

    readres2 = PMReadWord(i2c, buck, FREQUENCY_SWITCH, &data2);
    if (readres2 < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("FREQUENCY_SWITCH: %u\n", data2);
    }

    uint8_t databyte;
    int readbyte = PMReadByte(i2c, buck, STATUS_VOUT, &databyte);
    if (readbyte < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("STATUS_VOUT: %x\n", databyte);
    }

    readbyte = PMReadByte(i2c, buck, STATUS_IOUT, &databyte);
    if (readbyte < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("STATUS_IOUT: %x\n", databyte);
    }
    readbyte = PMReadByte(i2c, buck, ON_OFF_CONF, &databyte);
    if (readbyte < 0)
    {
        printf("Read Error\n");
    }
    else
    {
        printf("ON_OFF_CONF: %x\n", databyte);
    }
    printf("\n");
}