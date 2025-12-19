#ifndef CRC16_H
#define CRC16_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

// CRC-16-IBM polynomial:  0x8005
#define CRC16_POLY 0x8005

    /**
     * Calculate CRC-16 for given data
     * @param data: Input data buffer
     * @param len: Length of data in bytes
     * @return:  16-bit CRC value
     */
    uint16_t crc16_calculate(const uint8_t *data, size_t len);

    /**
     * Verify CRC-16 for received data
     * @param data:  Data buffer (message + CRC)
     * @param len: Total length including CRC (2 bytes)
     * @return: 1 if valid, 0 if error detected
     */
    int crc16_verify(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif // CRC16_H