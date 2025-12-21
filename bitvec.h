#ifndef BITVEC_H
#define BITVEC_H

#include <vector>
#include <cstdint>
#include <cstddef>

class BitVec
{
private:
    std::vector<uint8_t> bits;

public:
    void push(uint8_t b);
    size_t size() const;

    uint8_t operator[](size_t i) const;
    uint8_t &operator[](size_t i);

    std::vector<uint8_t> pack() const;
    static BitVec unpack(const uint8_t *data, size_t bytes);
};

#endif
