#include "bitvec.h"

void BitVec::push(uint8_t b)
{
    bits.push_back(b ? 1 : 0);
}

size_t BitVec::size() const
{
    return bits.size();
}

uint8_t BitVec::operator[](size_t i) const
{
    return bits[i];
}

uint8_t &BitVec::operator[](size_t i)
{
    return bits[i];
}

std::vector<uint8_t> BitVec::pack() const
{
    size_t bytes = (bits.size() + 7) / 8;
    std::vector<uint8_t> out(bytes, 0);

    for (size_t i = 0; i < bits.size(); i++)
        if (bits[i])
            out[i / 8] |= (1 << (7 - i % 8));

    return out;
}

BitVec BitVec::unpack(const uint8_t *data, size_t bytes)
{
    BitVec v;
    for (size_t i = 0; i < bytes; i++)
        for (int b = 7; b >= 0; b--)
            v.push((data[i] >> b) & 1);
    return v;
}
