#include "ecc.h"
#include "schnorr.h"

// ─── DWT cycle counter registers ───
#define DWT_CTRL   (*((volatile uint32_t*)0xE0001000))
#define DWT_CYCCNT (*((volatile uint32_t*)0xE0001004))
#define DEM_CR     (*((volatile uint32_t*)0xE000EDFC))
#define DEM_CR_TRCENA (1 << 24)
#define DWT_CTRL_CYCCNTENA (1 << 0)

static uint64_t rng_seed = 12345;

uint64_t get_next_r(void) {
    rng_seed = (rng_seed * 1103515245ULL + 12345ULL) % (N - 1);
    if (rng_seed == 0) rng_seed = 1;
    return rng_seed + 1;
}

void uart_init(void) {
    RCC_APB1ENR |= (1 << 17);        // enable USART2 clock
    RCC_AHB1ENR |= (1 << 0);         // enable GPIOA clock

    GPIOA_MODER &= ~(3 << 4);
    GPIOA_MODER |=  (2 << 4);

    GPIOA_AFRL &= ~(0xF << 8);
    GPIOA_AFRL |=  (7   << 8);

    USART2_BRR = 0x683;

    USART2_CR1 |= (1 << 13) | (1 << 3);
}


void uart_send_char(char c) {
    while (!(USART2_SR & (1 << 7)));
    USART2_DR = (uint32_t)c;
}


void uart_send_string(const char* s) {
    while (*s) uart_send_char(*s++);
}


void uart_send_number(uint32_t num) {
    char buf[12];
    int i = 0;
    if (num == 0) {
        buf[i++] = '0';
    } else {
        while (num > 0) {
            buf[i++] = '0' + (num % 10);
            num /= 10;
        }
        // reverse
        for (int a = 0, b = i - 1; a < b; a++, b--) {
            char tmp = buf[a];
            buf[a] = buf[b];
            buf[b] = tmp;
        }
    }
    buf[i++] = '\r';
    buf[i++] = '\n';
    for (int j = 0; j < i; j++) uart_send_char(buf[j]);
}

int main(void) {


    RCC_AHB1ENR |= (1 << 0);
    for (volatile int i = 0; i < 1000; i++);


    GPIOA_MODER |=  (1 << 10);
    GPIOA_MODER &= ~(1 << 11);


    uart_init();


    DEM_CR     |= DEM_CR_TRCENA;
    DWT_CYCCNT  = 0;
    DWT_CTRL   |= DWT_CTRL_CYCCNTENA;


    uint64_t x = 15;
    uint64_t e = 18;
    Point X = scalar_mult(x, G);

    uart_send_string("Ready\r\n");

    for (;;) {

        uint64_t r = get_next_r();
        SchnorrProof proof = schnorr_prove(x, r, e);
        bool valid = schnorr_verify(X, proof);

        if (valid) {
            uart_send_string("Proof: VALID\r\n");
        } else {
            uart_send_string("Proof: INVALID\r\n");
        }

        for (volatile int i = 0; i < 3000000; i++);
    }
}
