
#include "stm32h533_registers.h"

#define LED_PIN     5U

static void GPIOA_Init(void)
{
    /* Enable GPIOA clock */
    RCC_AHB2ENR |= (1U << 0);

    /* Configure PA5 as general-purpose output */
    GPIOA_MODER &= ~(3U << (LED_PIN * 2U));
    GPIOA_MODER |=  (1U << (LED_PIN * 2U));
}

int main(void)
{
    GPIOA_Init();

    /* LED ON */
    GPIOA_BSRR = (1U << LED_PIN);

    while (1)
    {
    }
}
