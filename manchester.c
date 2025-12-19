#include "manchester.h"
#include <string.h>

void manchester_encode(const uint8_t *input, size_t input_len,
                       uint8_t *output, size_t *output_len)
{
    size_t bit_pos = 0;

    // Clear output buffer
    memset(output, 0, input_len * 2);

    for (size_t i = 0; i < input_len; i++)
    {
        for (int j = 7; j >= 0; j--)
        {
            uint8_t bit = (input[i] >> j) & 1;

            if (bit == 1)
            {
                // '1' -> "10"
                output[bit_pos / 8] |= (1 << (7 - (bit_pos % 8)));
                bit_pos++;
                output[bit_pos / 8] &= ~(1 << (7 - (bit_pos % 8)));
                bit_pos++;
            }
            else
            {
                // '0' -> "01"
                output[bit_pos / 8] &= ~(1 << (7 - (bit_pos % 8)));
                bit_pos++;
                output[bit_pos / 8] |= (1 << (7 - (bit_pos % 8)));
                bit_pos++;
            }
        }
    }

    *output_len = bit_pos;
}

void manchester_decode(const uint8_t *input, size_t input_len,
                       uint8_t *output, size_t *output_len)
{
    size_t byte_pos = 0;
    size_t bit_in_byte = 0;

    // Clear output buffer
    memset(output, 0, input_len / 16 + 1);

    for (size_t i = 0; i + 1 < input_len; i += 2)
    {
        uint8_t first_bit = (input[i / 8] >> (7 - (i % 8))) & 1;
        uint8_t second_bit = (input[(i + 1) / 8] >> (7 - ((i + 1) % 8))) & 1;

        uint8_t decoded_bit;
        if (first_bit == 1 && second_bit == 0)
        {
            decoded_bit = 1; // "10" -> '1'
        }
        else if (first_bit == 0 && second_bit == 1)
        {
            decoded_bit = 0; // "01" -> '0'
        }
        else
        {
            // Invalid Manchester encoding, treat as 0
            decoded_bit = 0;
        }

        if (decoded_bit)
        {
            output[byte_pos] |= (1 << (7 - bit_in_byte));
        }

        bit_in_byte++;
        if (bit_in_byte == 8)
        {
            bit_in_byte = 0;
            byte_pos++;
        }
    }

    *output_len = byte_pos + (bit_in_byte > 0 ? 1 : 0);
}