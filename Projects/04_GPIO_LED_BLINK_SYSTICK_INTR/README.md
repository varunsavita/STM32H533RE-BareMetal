# Project 04 – GPIO LED Blink Using SysTick Interrupt

## 1. Objective

Implement LED blinking using the ARM Cortex-M33 SysTick timer in interrupt mode through direct register-level programming.

Unlike SysTick polling, the CPU does not need to continuously check the COUNTFLAG register. The SysTick interrupt handler executes automatically when the timer reaches its reload value.

## 2. Hardware

- Board: NUCLEO-H533RE
- MCU: STM32H533RE
- Core: ARM Cortex-M33
- Onboard LED: LD2
- GPIO Pin: PA5
- System Clock: 64 MHz

## 3. Development Environment

- Windows 11
- Visual Studio Code
- ARM GNU Toolchain
- GNU Make
- STM32CubeProgrammer
- Git

## 4. SysTick 

- SysTick interrupt configuration
- SysTick CTRL, LOAD and VAL registers
- SysTick exception handling
- Interrupt Service Routine (ISR)
- SysTick_Handler()
- Volatile variables
- Millisecond software timebase
- Non-blocking LED control

## 5. SysTick Configuration

| Parameter | Value |
|---|---:|
| System Clock | 64 MHz |
| Clock Source | HCLK |
| Reload Value | 63999 |
| Interrupt Interval | 1 ms |
| LED Toggle Interval | 500 ms |

Calculation:

```c
LOAD = (SystemCoreClock / 1000U) - 1U;
LOAD = (64000000U / 1000U) - 1U;
LOAD = 63999U;
```

## 6. Working Principle

1. Enable GPIOA peripheral clock.
2. Configure PA5 as output.
3. Configure SysTick to generate an interrupt every 1 ms.
4. Enable the SysTick interrupt.
5. Implement `SysTick_Handler()`.
6. Increment a global millisecond counter inside the interrupt handler.
7. Check elapsed time in the main loop.
8. Toggle the LED every 500 ms.

## 7. Interrupt-Based Architecture

```text
              System Clock (64 MHz)
                       |
                       v
                 SysTick Timer
                       |
                 Every 1 ms
                       |
                       v
                SysTick Interrupt
                       |
                       v
                SysTick_Handler()
                       |
                 Increment ms_ticks
                       |
                       v
                  Main Loop
                       |
             Check elapsed 500 ms
                       |
                       v
                  Toggle LED
```

## 8. Build Instructions

Open the terminal in this project directory:

```powershell
mingw32-make clean
mingw32-make
```

Generated files are available in the `build/` directory.

## 9. Flash Instructions

Use STM32CubeProgrammer:

- Interface: ST-LINK / SWD
- Binary file: `build/gpio_led_blink_systick_interrupt.bin`
- Start Address: `0x08000000`


