
#include "stm32h533xx.h"

#define LED_PIN             5U

#define SYSTEM_CLOCK_HZ     64000000U
#define SYSTICK_INTERVAL_HZ 1000U

static void GPIOA_Init(void)
{
    /* Enable GPIOA clock */
    RCC->AHB2ENR |= (1U << 0);

    /* Configure PA5 as output */
    GPIOA->MODER &= ~(3U << (LED_PIN * 2U));
    GPIOA->MODER |=  (1U << (LED_PIN * 2U));
}

static void SysTick_Init(void)
{
    /* Disable SysTick */
    SysTick->CTRL = 0U;

    /* Configure 1 ms reload value */
    SysTick->LOAD =
        (SYSTEM_CLOCK_HZ / SYSTICK_INTERVAL_HZ) - 1U;

    /* Clear current counter */
    SysTick->VAL = 0U;

    /* Enable counter and select HCLK */
    SysTick->CTRL =
        SysTick_CTRL_ENABLE_Msk |
        SysTick_CTRL_CLKSOURCE_Msk;
}

static void SysTick_Delay_1ms(void)
{
    while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U)
    {
        /* Wait for counter to reach zero */
    }
}

static void SysTick_Delay_ms(uint32_t delay_ms)
{
    for (uint32_t i = 0U; i < delay_ms; i++)
    {
        SysTick_Delay_1ms();
    }
}

int main(void)
{
    GPIOA_Init();
    SysTick_Init();

    while (1)
    {
        /* LED ON */
        GPIOA->BSRR = (1U << LED_PIN);

        SysTick_Delay_ms(500U);

        /* LED OFF */
        GPIOA->BSRR = (1U << (LED_PIN + 16U));

        SysTick_Delay_ms(500U);
    }
}
