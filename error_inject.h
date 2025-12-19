#ifndef ERROR_INJECT_H
#define ERROR_INJECT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * Inject single bit error at specified position
     */
    void inject_single_bit_error(uint8_t *data, size_t data_len_bits, size_t bit_pos);

    /**
     * Inject two isolated bit errors
     */
    void inject_two_isolated_errors(uint8_t *data, size_t data_len_bits,
                                    size_t pos1, size_t pos2);

    /**
     * Inject odd number of bit errors
     */
    void inject_odd_errors(uint8_t *data, size_t data_len_bits, int count);

    /**
     * Inject burst error of specified size
     */
    void inject_burst_error(uint8_t *data, size_t data_len_bits,
                            size_t start_pos, size_t burst_size);

#ifdef __cplusplus
}
#endif

#endif // ERROR_INJECT_H