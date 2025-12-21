#ifndef CRC16_H
#define CRC16_H

#include <cstdint>
#include <cstddef>

uint16_t crc16_ccitt(const uint8_t *data, size_t len);

#endif
