
#ifndef STM32H533_REGISTERS_H
#define STM32H533_REGISTERS_H

#include <stdint.h>

/* Peripheral base addresses */
#define RCC_BASE             (0x44020C00UL)
#define GPIOA_BASE           (0x42020000UL)

/* RCC register offsets */
#define RCC_AHB2ENR_OFFSET   (0x08CUL)

/* GPIO register offsets */
#define GPIO_MODER_OFFSET    (0x00UL)
#define GPIO_OTYPER_OFFSET   (0x04UL)
#define GPIO_OSPEEDR_OFFSET  (0x08UL)
#define GPIO_PUPDR_OFFSET    (0x0CUL)
#define GPIO_IDR_OFFSET      (0x10UL)
#define GPIO_ODR_OFFSET      (0x14UL)
#define GPIO_BSRR_OFFSET     (0x18UL)

/* RCC register definitions */
#define RCC_AHB2ENR     (*(volatile uint32_t *)(RCC_BASE + RCC_AHB2ENR_OFFSET))

/* GPIOA register definitions */
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + GPIO_MODER_OFFSET))
#define GPIOA_OTYPER    (*(volatile uint32_t *)(GPIOA_BASE + GPIO_OTYPER_OFFSET))
#define GPIOA_OSPEEDR   (*(volatile uint32_t *)(GPIOA_BASE + GPIO_OSPEEDR_OFFSET))
#define GPIOA_PUPDR     (*(volatile uint32_t *)(GPIOA_BASE + GPIO_PUPDR_OFFSET))
#define GPIOA_IDR       (*(volatile uint32_t *)(GPIOA_BASE + GPIO_IDR_OFFSET))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + GPIO_ODR_OFFSET))
#define GPIOA_BSRR      (*(volatile uint32_t *)(GPIOA_BASE + GPIO_BSRR_OFFSET))

#endif
