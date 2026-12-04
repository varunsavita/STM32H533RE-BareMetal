
#include <stdint.h>
#include "stm32h533xx.h"

/* LED configuration */
#define LED_PIN                 5U

/* Clock configuration */
#define SYSTEM_CLOCK_HZ         64000000U
#define SYSTICK_INTERVAL_HZ     1000U

/* LED toggle interval */
#define LED_TOGGLE_INTERVAL_MS  1000U

/* Incremented every 1 ms by SysTick_Handler */
static volatile uint32_t g_ms_ticks = 0U;


/* GPIO initialization */
static void GPIOA_Init(void)
{
    /* Enable GPIOA peripheral clock */
    RCC->AHB2ENR |= (1U << 0);

    /* Configure PA5 as output mode */
    GPIOA->MODER &= ~(3U << (LED_PIN * 2U));
    GPIOA->MODER |=  (1U << (LED_PIN * 2U));

    /* Initially turn LED OFF */
    GPIOA->BSRR = (1U << (LED_PIN + 16U));
}


/* SysTick initialization */
static void SysTick_Init(void)
{
    /* Disable SysTick before configuration */
    SysTick->CTRL = 0U;

    /* Configure 1 ms reload value */
    SysTick->LOAD =
        (SYSTEM_CLOCK_HZ / SYSTICK_INTERVAL_HZ) - 1U;

    /* Clear current counter value */
    SysTick->VAL = 0U;

    /* Enable SysTick, interrupt and processor clock */
    SysTick->CTRL =
        SysTick_CTRL_ENABLE_Msk |
        SysTick_CTRL_TICKINT_Msk |
        SysTick_CTRL_CLKSOURCE_Msk;
}


/* SysTick interrupt handler */
void SysTick_Handler(void)
{
    g_ms_ticks++;
}


int main(void)
{
    uint32_t previous_toggle_time = 0U;
    uint32_t current_time = 0U;
    uint8_t led_state = 0U;

    GPIOA_Init();

    SysTick_Init();

    while (1)
    {
        /* Read system millisecond counter */
        current_time = g_ms_ticks;

        /* Check whether 500 ms has elapsed */
        if ((uint32_t)(current_time - previous_toggle_time)
            >= LED_TOGGLE_INTERVAL_MS)
        {
            previous_toggle_time = current_time;

            /* Toggle LED state */
            led_state ^= 1U;

            if (led_state != 0U)
            {
                /* LED ON */
                GPIOA->BSRR = (1U << LED_PIN);
            }
            else
            {
                /* LED OFF */
                GPIOA->BSRR = (1U << (LED_PIN + 16U));
            }
        }
    }
}
