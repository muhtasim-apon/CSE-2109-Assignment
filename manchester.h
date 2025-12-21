#ifndef MANCHESTER_H
#define MANCHESTER_H

#include "bitvec.h"

BitVec manchester_encode(const BitVec &in);
bool manchester_decode(const BitVec &in, BitVec &out);

#endif
