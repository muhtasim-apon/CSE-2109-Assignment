#include "error_inject.h"
#include <stdlib.h>
#include <time.h>

static void flip_bit(uint8_t *data, size_t bit_pos)
{
    size_t byte_idx = bit_pos / 8;
    size_t bit_idx = 7 - (bit_pos % 8);
    data[byte_idx] ^= (1 << bit_idx);
}

void inject_single_bit_error(uint8_t *data, size_t data_len_bits, size_t bit_pos)
{
    if (bit_pos < data_len_bits)
    {
        flip_bit(data, bit_pos);
    }
}

void inject_two_isolated_errors(uint8_t *data, size_t data_len_bits,
                                size_t pos1, size_t pos2)
{
    if (pos1 < data_len_bits)
    {
        flip_bit(data, pos1);
    }
    if (pos2 < data_len_bits && pos2 != pos1)
    {
        flip_bit(data, pos2);
    }
}

void inject_odd_errors(uint8_t *data, size_t data_len_bits, int count)
{
    if (count % 2 == 0)
    {
        count++; // Ensure odd
    }

    srand(time(NULL));

    for (int i = 0; i < count && i < (int)data_len_bits; i++)
    {
        size_t pos = rand() % data_len_bits;
        flip_bit(data, pos);
    }
}

void inject_burst_error(uint8_t *data, size_t data_len_bits,
                        size_t start_pos, size_t burst_size)
{
    for (size_t i = 0; i < burst_size; i++)
    {
        size_t pos = start_pos + i;
        if (pos < data_len_bits)
        {
            flip_bit(data, pos);
        }
    }
}