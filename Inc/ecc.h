#ifndef ECC_H
#define ECC_H
#include <stdint.h>
#define RCC_AHB1ENR   (*((volatile uint32_t*)0x40023830))
#define GPIOA_MODER   (*((volatile uint32_t*)0x40020000))
#define GPIOA_ODR     (*((volatile uint32_t*)0x40020014))
#define RCC_APB1ENR   (*((volatile uint32_t*)0x40023840))
#define GPIOA_AFRL    (*((volatile uint32_t*)0x40020020))
#define USART2_SR     (*((volatile uint32_t*)0x40004400))
#define USART2_DR     (*((volatile uint32_t*)0x40004404))
#define USART2_BRR    (*((volatile uint32_t*)0x40004408))
#define USART2_CR1    (*((volatile uint32_t*)0x4000440C))


const uint64_t P = 2147483629;
const uint64_t A = 2;
const uint64_t N = 2147483647;

struct Point {
    uint64_t x;
    uint64_t y;
    bool is_infinity;
};

extern const Point G;

uint64_t mod_inv(uint64_t a, uint64_t m);
Point point_double(Point p);
Point point_add(Point p, Point q);
Point scalar_mult(uint64_t k, Point p);

#endif
