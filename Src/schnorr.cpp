#include "schnorr.h"
#include "trigger.h"

SchnorrProof schnorr_prove(uint64_t x, uint64_t r, uint64_t e) {

	    trigger_high();
	    Point R = scalar_mult(r, G);
	    trigger_low();

    uint64_t s = (r + e * x) % N;

    return {R, e, s};
}

bool schnorr_verify(Point X, SchnorrProof proof) {
    Point lhs = scalar_mult(proof.s, G);
    Point eX  = scalar_mult(proof.e, X);
    Point rhs = point_add(proof.R, eX);

    return (lhs.x == rhs.x) && (lhs.y == rhs.y);
}
SchnorrProof schnorr_prove_ladder(uint64_t x, uint64_t r, uint64_t e) {
    Point R = scalar_mult(r, G);  // R = r*G (using ladder)
    uint64_t s = (r + e * x) % N;
    return {R, s};
}
