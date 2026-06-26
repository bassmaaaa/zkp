#include "ecc.h"

const Point G = {2, 212016333, false};

static uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t m) {
    uint64_t result = 1;
    base = base % m;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % m;
        exp = exp / 2;
        base = (base * base) % m;
    }
    return result;
}

uint64_t mod_inv(uint64_t a, uint64_t m) {
    return mod_pow(a, m - 2, m);
}


Point point_double(Point p) {
    if (p.is_infinity) return p;

    uint64_t lambda = ((3 * p.x % P * p.x % P) + A) % P;
    lambda = lambda * mod_inv(2 * p.y % P, P) % P;

    uint64_t rx = (lambda * lambda % P + 2 * P - 2 * p.x % P) % P;
    uint64_t ry = (lambda * (p.x + P - rx) % P + P - p.y) % P;

    return {rx, ry, false};
}

Point point_add(Point p, Point q) {
    if (p.is_infinity) return q;
    if (q.is_infinity) return p;

    uint64_t lambda = ((q.y + P - p.y) % P) * mod_inv((q.x + P - p.x) % P, P) % P;

    uint64_t rx = (lambda * lambda % P + 2 * P - p.x - q.x) % P;
    uint64_t ry = (lambda * (p.x + P - rx) % P + P - p.y) % P;

    return {rx, ry, false};
}

Point scalar_mult(uint64_t k, Point p) {
    Point R0 = {0, 0, true};
    Point R1 = p;

    int bits = 0;
    uint64_t tmp = k;
    while (tmp > 0) { bits++; tmp >>= 1; }

    for (int i = bits - 1; i >= 0; i--) {
        uint64_t bit = (k >> i) & 1;

        if (bit == 0) {
            R1 = point_add(R0, R1);
            R0 = point_double(R0);
        } else {
            R0 = point_add(R0, R1);
            R1 = point_double(R1);
        }
    }

    return R0;
}
