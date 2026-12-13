# STM32 UART Command Line Interface

A bare-metal command line interface for the **STM32L552ZE** (Arm Cortex-M33) microcontroller, written in C with the STM32 HAL.
The board receives text commands over a serial terminal and uses them to control a 7-segment display and two LEDs. A push button counts up or down, with debouncing done in software.

The whole application is interrupt-driven: after initialization, the main loop stays empty, and every action starts from a UART, GPIO or timer interrupt.

Midterm project, Afeka College. Team: Alon Etos, Daniel Sultan.

---

## Features

| Feature | Peripheral | How it works |
|---|---|---|
| Command line over serial | LPUART1, 115200 8N1 | Receives one byte per interrupt, echoes it, and keeps a 32-byte line buffer |
| 7-segment display | 7 GPIO outputs | A lookup table maps each digit 0–9 to a segment bit pattern |
| Button counter | KEY1 on EXTI9, falling edge | Each confirmed press moves the digit up or down, wrapping 9→0 and 0→9 |
| Software debouncing | TIM2, one-pulse mode | A 20 ms window after the first edge; the press counts only if the button is still down when it ends |
| Dimmed LED | TIM5 channel 3, PWM | LED6 runs at 1 kHz with a 5% duty cycle |
| Red LED | GPIO output, active low | Switched on and off from the command line |

---

## Commands

Open a serial terminal and type a command followed by Enter. Commands are case-sensitive.

| Command | Action | Reply |
|---|---|---|
| `SHOW X` | Display digit X (0–9) | `OK: SHOW X` |
| `UP` | Each KEY1 press counts up | `OK: UP` |
| `DOWN` | Each KEY1 press counts down | `OK: DOWN` |
| `RGB_R ON` | Turn the red LED on | `OK: RGB_R ON` |
| `RGB_R OFF` | Turn the red LED off | `OK: RGB_R OFF` |
| `LED6 ON` | Start the LED6 PWM | `OK: LED6 ON` |
| `LED6 OFF` | Stop the LED6 PWM | `OK: LED6 OFF` |
| anything else | – | `INVALID` |

On reset, the board prints the command menu and a `> ` prompt, shows `0` on the display, turns the red LED off and starts LED6 at low brightness.

Example session:

```
> SHOW 7
OK: SHOW 7
> DOWN
OK: DOWN
> RGB_R ON
OK: RGB_R ON
> BLINK
INVALID
>
```

---

## How the code works

### Startup (`main`)

1. `HAL_Init()` and `SystemClock_Config()` set the system clock to 110 MHz (MSI 4 MHz → PLL ×55 / 2).
2. The CubeMX-generated `MX_..._Init()` functions configure GPIO, the instruction cache, LPUART1, TIM2 and TIM5.
3. Initial state: digit `0` on the display, red LED off, LED6 PWM started.
4. The menu and prompt are sent over UART.
5. `HAL_UART_Receive_IT()` arms reception of the first byte.
6. The CPU enters an empty `while (1)` loop. From here on, everything runs in interrupt callbacks.

### Command parser (`HAL_UART_RxCpltCallback`)

The UART interrupt fires once for every received byte. The callback works as a small state machine:

- **Regular character:** if there is room (up to 31 characters), it is appended to `command[]` and echoed back to the terminal.
- **Line too long:** on the 32nd character it prints `INVALID`, clears the buffer and sets `overflow = 1`. Every character after that is ignored until Enter.
- **Enter (`\r` or `\n`):**
  - After an overflow, it resets the flag and prints a new prompt.
  - With a non-empty line, it null-terminates the buffer, compares it to the known commands with `strcmp` / `strncmp`, carries out the action, replies `OK: ...` or `INVALID`, and clears the buffer.
  - An empty line is ignored, so a terminal that sends `\r\n` does not produce a second reply.
- At the end of every call it re-arms `HAL_UART_Receive_IT()`, because the HAL stops receiving after each completed transfer.

`SHOW X` is checked by length (exactly 6 characters), prefix (`"SHOW "`) and range (`'0'`–`'9'`). The digit is converted from ASCII with `command[5] - '0'`.

### Button debouncing (`HAL_GPIO_EXTI_Falling_Callback` + `HAL_TIM_PeriodElapsedCallback`)

A mechanical button produces several edges for a single press. To count each press once:

1. The first falling edge on KEY1 raises an EXTI interrupt. If no debounce window is open, the callback sets `debounce_busy = 1` and starts TIM2.
2. Further edges during the window are ignored, because `debounce_busy` is set.
3. After 20 ms the TIM2 interrupt fires. The callback stops the timer and reads KEY1 again:
   - If it is still low (pressed), this is a real press. The digit moves up (`(digit + 1) % 10`) or down (`(digit + 9) % 10`), depending on the current direction, and the display is updated.
   - If not, the edge was noise and nothing changes.
4. `debounce_busy` is cleared, ready for the next press.

Variables shared between interrupts (`digit`, `isUp`, `debounce_busy`) are declared `volatile`.

### 7-segment driver (`sevenseg.c`)

`digit_patterns[10]` holds one byte per digit, with one bit per segment in the order `G F E D C B A`. For example, `1` is `0b0000110` (segments B and C).
`SevenSeg_WritePattern()` writes each bit to its own GPIO pin, and `SevenSeg_ShowDigit()` is the public function the rest of the code calls.

### LEDs

- **LED6** is driven by TIM5 in PWM mode. Starting and stopping the PWM turns it on and off. The `led6_on` flag prevents starting or stopping it twice.
- **RGB_R** is a plain GPIO output wired active low: writing `RESET` turns it on and `SET` turns it off.

---

## Timing calculations

System clock: 110 MHz.

| Timer | Prescaler | Timer clock | Period | Result |
|---|---|---|---|---|
| TIM2 (debounce) | 11000 | 10 kHz | 200 counts | 20 ms, one pulse |
| TIM5 (PWM) | 110 | 1 MHz | 1000 counts, pulse 50 | 1 kHz, 5% duty cycle |

---

## Pin mapping

| Signal | Pin | Mode |
|---|---|---|
| SEG7_A | PG14 | GPIO output |
| SEG7_B | PG4 | GPIO output |
| SEG7_C | PE0 | GPIO output |
| SEG7_D | PF13 | GPIO output |
| SEG7_E | PF15 | GPIO output |
| SEG7_F | PF11 | GPIO output |
| SEG7_G | PF12 | GPIO output |
| KEY1 | PC9 | EXTI9, falling edge |
| RGB_R | PD10 | GPIO output, active low |
| LED6 | PF8 | TIM5_CH3 (PWM) |
| LPUART1_TX | PG7 | To the ST-LINK virtual COM port |
| LPUART1_RX | PG8 | From the ST-LINK virtual COM port |

---

## Project structure

```
CLI-EX/
├── Core/
│   ├── Inc/
│   │   ├── main.h              pin definitions (generated from the .ioc)
│   │   └── sevenseg.h          7-segment driver interface
│   ├── Src/
│   │   ├── main.c              peripheral setup, command parser, button and timer callbacks
│   │   ├── sevenseg.c          7-segment driver
│   │   └── stm32l5xx_it.c      interrupt handlers (EXTI9, TIM2, LPUART1) that call the HAL
│   └── Startup/                startup assembly and vector table
├── Drivers/                    STM32 HAL and CMSIS (generated by CubeMX)
├── CLI-EX.ioc                  STM32CubeMX pin and peripheral configuration
└── STM32L552ZETXQ_FLASH.ld     linker script
```

The application code is in `main.c` (inside the `USER CODE` sections) and in `sevenseg.c` / `sevenseg.h`. Everything else is generated by STM32CubeMX.

---

## Build and run

**Requirements:** STM32CubeIDE, an STM32L552ZE board connected over ST-LINK, and a serial terminal (PuTTY, Tera Term or the CubeIDE terminal).

1. In STM32CubeIDE: **File → Import → General → Existing Projects into Workspace**, and select this folder.
2. Build the project (**Project → Build Project**).
3. Flash it to the board (**Run → Run**).
4. Open the board's ST-LINK virtual COM port at **115200 baud, 8 data bits, no parity, 1 stop bit**.
5. Press reset on the board. The menu appears, and you can type commands.
