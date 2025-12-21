#include "manchester.h"

BitVec manchester_encode(const BitVec &in)
{
    BitVec out;

    for (size_t i = 0; i < in.size(); ++i)
    {
        if (in[i] == 0)
        {

            out.push(0);
            out.push(1);
        }
        else
        {

            out.push(1);
            out.push(0);
        }
    }
    return out;
}

bool manchester_decode(const BitVec &in, BitVec &out)
{
    if (in.size() % 2 != 0)
        return false;

    for (size_t i = 0; i < in.size(); i += 2)
    {
        if (in[i] == 0 && in[i + 1] == 1)
            out.push(0);
        else if (in[i] == 1 && in[i + 1] == 0)
            out.push(1);
        else
            return false;
    }
    return true;
}
