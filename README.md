# CO3009 – Two-way Traffic Light on XNUCLEO-F103RB

Course project for Microprocessors – Microcontrollers (CO3009), HCMUT.

## Members

| Name | Student ID | GitHub |
|---|---|---|
| Tang Thanh Truong (leader) | 2413750 | @3tfirstchoice |
| Huynh Gia Bao | 2410232 | @uninghetvatli |

## Hardware

| Device | Connector | STM32 pins |
|---|---|---|
| Traffic light 1 | D3 – D4 | PB3 (A), PB5 (B) |
| Traffic light 2 | D5 – D6 | PB4 (A), PB10 (B) |
| Buttons 1, 2 | D7 – D8 | PA8, PA9 |
| Buttons 3, 4 | D9 – D10 | PC7, PB6 |
| DHT20 (0x38), LCD 16x2 PCF8574 (0x21) | I2C1 | PB8 (SCL), PB9 (SDA) |
| LED LD2 / USER button | on board | PA5 / PC13 |

Light combination (A, B): 00 off, 01 yellow, 10 green, 11 red.

## Features

- Automatic mode: the two roads cycle Red – Green – Yellow with the set durations
- Manual mode: the lights change with a button
- Tuning mode: set the Red, Green and Yellow durations, shown on the LCD
- Environment display: temperature and humidity from the DHT20 on the LCD
- O(1) scheduler (array, sorted by run time, relative delays) with one-shot tasks

## Project structure

```
TrafficLight/Core/
  Inc/, Src/
    scheduler, sch_port     O(1) scheduler
    software_timer          timers ticked every 10 ms
    button                  debounce, press and long-press flags
    traffic_light           traffic_set(road, colour)
    lcd                     16x2 LCD over I2C
    dht20                   temperature and humidity over I2C
    global                  shared status and durations
    fsm_automatic           automatic mode
    fsm_manual              manual mode
    fsm_tuning              tuning mode
    display                 LCD screen of each mode
    main                    init and scheduler tasks
```

Only the modules (button, traffic_light, lcd, dht20) and main.c call HAL.

## Build and flash

1. Open the `TrafficLight` project in STM32CubeIDE and build it (Ctrl+B). The output file is `TrafficLight/Debug/TrafficLight.elf`.
2. Connect the board with a USB cable and open STM32CubeProgrammer.
3. Select ST-LINK on the right panel, then press Connect.
4. Open the Erasing & Programming tab, browse to `TrafficLight.elf`, tick Verify programming and Run after programming.
5. Press Start Programming, then Disconnect. The board starts in automatic mode.

## Usage

| Button | Automatic | Manual | Tuning |
|---|---|---|---|
| BTN_1 (D7) | to manual | to tuning | to automatic (unsaved values dropped) |
| BTN_2 (D8) | – | next lights | next light to set: Red → Green → Yellow |
| BTN_3 (D9) | – | – | press: +1 s, hold: −1 s (repeats) |
| BTN_4 (D10) | – | – | save |

- Default durations: Red 5 s, Green 3 s, Yellow 2 s.
- Rule: Red = Green + Yellow, each value 1 – 99 s. A save that breaks the rule is refused and the LCD shows `ERROR: R != G+Y`.
- Automatic → manual keeps the lights as they are. In tuning mode the colour being set blinks, the two roads take turns. Tuning → automatic starts again from Red 1 – Green 2.
- The two roads are never green at the same time.

LCD: `AUTO R5 G3 Y2` / `MANUAL` / `SET RED: 5` on row 0, `T:27C H:65%` or the tuning values on row 1.
