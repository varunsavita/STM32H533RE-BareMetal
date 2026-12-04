# Project 03 – GPIO LED Blink Using SysTick

## 1. Objective

Implement LED blinking using the ARM Cortex-M33 SysTick hardware timer through direct register-level programming.

This project uses SysTick polling instead of a software delay loop.

## 2. Hardware

- Board: NUCLEO-H533RE
- MCU: STM32H533RE
- Core: ARM Cortex-M33
- Onboard LED: LD2
- GPIO Pin: PA5
- System Clock: 64 MHz

## 3. ARM systick details

- [Windows 11](https://support.arm.com/documentation/100235/0004/the-cortex-m33-peripherals/system-timer--systick/systick-calibration-value-register?utm_source=chatgpt.com)


## 4. Concepts Covered

- SysTick timer architecture
- SysTick register configuration
- CTRL, LOAD and VAL registers
- COUNTFLAG polling
- HCLK clock source selection
- GPIO register configuration
- Hardware timer-based delay

## 5. SysTick Configuration

| Parameter | Value |
|---|---:|
| System Clock | 64 MHz |
| Clock Source | HCLK |
| SysTick Reload Value | 63999 |
| Timer Interval | 1 ms |
| LED ON Duration | 500 ms |
| LED OFF Duration | 500 ms |

Calculation:

```c
LOAD = (SystemCoreClock / 1000U) - 1U;
LOAD = (64000000U / 1000U) - 1U;
LOAD = 63999U;
```

## 6. Working Principle

1. Enable GPIOA peripheral clock.
2. Configure PA5 as output.
3. Configure SysTick for a 1 ms interval.
4. Enable the SysTick counter.
5. Poll COUNTFLAG to detect timer completion.
6. Keep the LED ON for 500 ms.
7. Turn the LED OFF for 500 ms.
8. Repeat continuously.

## 7. Build Instructions

Open the terminal in this project directory:

```powershell
mingw32-make clean
mingw32-make
```

Generated files are available in the `build/` directory.

## 8. Flash Instructions

Use STM32CubeProgrammer:

- Interface: ST-LINK / SWD
- Binary file: `build/gpio_led_blink_systick.bin`
- Start Address: `0x08000000`


