#include "trigger.h"
#include "ecc.h"  // for GPIOA_ODR definition

void trigger_high() {
	GPIOA_ODR |= (1 << 5);
}

void trigger_low() {
    GPIOA_ODR &= ~(1 << 5);
}
