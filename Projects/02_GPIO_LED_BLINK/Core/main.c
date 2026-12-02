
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

/*
 * Simple software delay.
 */
static void delay(volatile uint32_t count)
{
    while (count > 0U)
    {
        count--;
    }
}


int main(void)
{
    GPIOA_Init();

    while(1) {
        
        /* LED ON */
        GPIOA_BSRR = (1U << LED_PIN);

        delay(100000U);

        /* LED OFF */
        GPIOA_BSRR = (1U << (LED_PIN + 16U));

        delay(100000U);
        
    }
    

}
