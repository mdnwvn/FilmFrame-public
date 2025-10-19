#include <pmbus.h>

int PMReadWord(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint16_t *dst) {
    int wroteCommand = i2c_write_blocking(i2c, addr, &cmnd, 1, true);
    if (wroteCommand == PICO_ERROR_GENERIC || wroteCommand != 1)  {
        return -1;
    }
    int readData = i2c_read_blocking(i2c, addr, (uint8_t*) dst, 2, false);
    if (readData == PICO_ERROR_GENERIC) {
        return -2;
    }
    return readData;
}

int PMReadByte(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint8_t *dst) {
    int wroteCommand = i2c_write_blocking(i2c, addr, &cmnd, 1, true);
    if (wroteCommand == PICO_ERROR_GENERIC || wroteCommand != 1)  {
        return -1;
    }
    int readData = i2c_read_blocking(i2c, addr, (uint8_t*) dst, 2, false);
    if (readData == PICO_ERROR_GENERIC) {
        return -2;
    }
    return readData;
}

int PMWriteWord(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint16_t word) {

    // A byte array of the command, the low byte of the word, and the high byte of the word
    uint8_t commandData[3] = {cmnd, word & 0xFF, (word >> 8) & 0xFF};

    int wroteCommand = i2c_write_blocking(i2c, addr, (uint8_t*) &commandData, 3, false);
    if (wroteCommand == PICO_ERROR_GENERIC || wroteCommand != 3)  {
        return -1;
    }
    return 0;
}

int PMWriteByte(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd, uint8_t byte) {

    // A byte array of the command and the data byte.
    uint8_t commandData[2] = {cmnd, byte};

    int wroteCommand = i2c_write_blocking(i2c, addr, (uint8_t*) &commandData, 2, false);
    if (wroteCommand == PICO_ERROR_GENERIC || wroteCommand != 2)  {
        return -1;
    }
    return 0;
}

int PMPutCommand(i2c_inst_t *i2c, uint8_t addr, uint8_t cmnd) {
    int wroteCommand = i2c_write_blocking(i2c, addr, &cmnd, 1, false);
    if (wroteCommand == PICO_ERROR_GENERIC || wroteCommand != 2)  {
        return -1;
    }
    return 0;
}