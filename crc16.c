#include "crc16.h"

uint16_t crc16_calculate(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;

    for (size_t i = 0; i < len; i++)
    {
        crc ^= (uint16_t)data[i] << 8;

        for (int j = 0; j < 8; j++)
        {
            if (crc & 0x8000)
            {
                crc = (crc << 1) ^ CRC16_POLY;
            }
            else
            {
                crc = crc << 1;
            }
        }
    }

    return crc;
}

int crc16_verify(const uint8_t *data, size_t len)
{
    if (len < 2)
    {
        return 0; // Invalid length
    }

    // Calculate CRC for message part (excluding last 2 bytes)
    uint16_t calculated_crc = crc16_calculate(data, len - 2);

    // Extract received CRC (last 2 bytes)
    uint16_t received_crc = ((uint16_t)data[len - 2] << 8) | data[len - 1];

    return (calculated_crc == received_crc) ? 1 : 0;
}