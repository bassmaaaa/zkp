#ifndef SCHNORR_H
#define SCHNORR_H

#include "ecc.h"

struct SchnorrProof {
    Point R;       // commitment
    uint64_t e;    // challenge
    uint64_t s;    // response
};


SchnorrProof schnorr_prove(uint64_t x, uint64_t r, uint64_t e);
bool schnorr_verify(Point X, SchnorrProof proof);

#endif
