#ifndef MANCHESTER_H
#define MANCHESTER_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * Manchester encoding:
     * Bit '1' -> "10"
     * Bit '0' -> "01"
     *
     * @param input: Input byte array
     * @param input_len: Length of input in bytes
     * @param output: Output bit array (should be allocated to at least input_len * 16 bits)
     * @param output_len:  Pointer to store output length in bits
     */
    void manchester_encode(const uint8_t *input, size_t input_len,
                           uint8_t *output, size_t *output_len);

    /**
     * Manchester decoding:
     * "10" -> Bit '1'
     * "01" -> Bit '0'
     *
     * @param input: Input bit array (Manchester encoded)
     * @param input_len: Length of input in bits
     * @param output: Output byte array
     * @param output_len:  Pointer to store output length in bytes
     */
    void manchester_decode(const uint8_t *input, size_t input_len,
                           uint8_t *output, size_t *output_len);

#ifdef __cplusplus
}
#endif

#endif // MANCHESTER_H