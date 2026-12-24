/*
 * lcd.c
 *
 *  Created on: Dec 5, 2026
 *      Author: Gia Bao
 */

#include <stdio.h>
#include <string.h>
#include "lcd.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDRESS     (0x21 << 1)     // 7-bit address shifted for HAL
#define LCD_ROWS        2
#define LCD_COLS        16

#define LCD_RS          0x01            // 0 = command, 1 = character
#define LCD_EN          0x04
#define LCD_BACKLIGHT   0x08

#define CMD_4BIT_2LINE  0x28
#define CMD_CLEAR       0x01
#define CMD_ENTRY_MODE  0x06
#define CMD_DISPLAY_ON  0x0C            // display on, cursor off
#define CMD_SET_ADDRESS 0x80            // + 0x00 for row 0, + 0x40 for row 1

#define INIT_STEPS      13

static char screen[LCD_ROWS][LCD_COLS];     // text the LCD should show
static char shown[LCD_ROWS][LCD_COLS];      // text the LCD shows now
static int cursor_row = 0;
static int cursor_col = 0;
static int init_step = 0;

/* ---------------- Low level: bytes to the PCF8574 ---------------- */

static int add_byte(uint8_t *buf, uint8_t value, uint8_t rs)
{
    uint8_t high = (value & 0xF0) | LCD_BACKLIGHT | rs;
    uint8_t low  = ((value << 4) & 0xF0) | LCD_BACKLIGHT | rs;

    buf[0] = high | LCD_EN;
    buf[1] = high;
    buf[2] = low | LCD_EN;
    buf[3] = low;
    return 4;
}

static void lcd_send_cmd(uint8_t cmd)
{
    uint8_t buf[4];
    add_byte(buf, cmd, 0);
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, buf, 4, 5);
}

// Only the high nibble, used before 4-bit mode is on
static void lcd_send_nibble(uint8_t nibble)
{
    uint8_t buf[2];
    buf[0] = nibble | LCD_BACKLIGHT | LCD_EN;
    buf[1] = nibble | LCD_BACKLIGHT;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, buf, 2, 5);
}

static void lcd_send_row(int row)
{
    uint8_t buf[4 * (LCD_COLS + 1)];
    int n = 0;

    n += add_byte(&buf[n], CMD_SET_ADDRESS + row * 0x40, 0);
    for (int col = 0; col < LCD_COLS; col++)
    {
        n += add_byte(&buf[n], screen[row][col], LCD_RS);
    }
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, buf, n, 10);
}

/* ---------------- Screen buffer ---------------- */

static void put_char(int row, int col, char c)
{
    if (row >= 0 && row < LCD_ROWS && col >= 0 && col < LCD_COLS)
    {
        screen[row][col] = c;
    }
}

void lcd_init(void)
{
    init_step = 0;
    lcd_clear();
    memset(shown, 0, sizeof(shown));
}

void lcd_clear(void)
{
    for (int row = 0; row < LCD_ROWS; row++)
    {
        for (int col = 0; col < LCD_COLS; col++)
        {
            put_char(row, col, ' ');
        }
    }
    lcd_set_cursor(0, 0);
}

void lcd_set_cursor(int row, int col)
{
    cursor_row = row;
    cursor_col = col;
}

void lcd_print_string(const char *text)
{
    while (*text != '\0')
    {
        put_char(cursor_row, cursor_col, *text);
        cursor_col++;
        text++;
    }
}

void lcd_print_number(int number)
{
    char text[12];
    sprintf(text, "%d", number);
    lcd_print_string(text);
}

/* ---------------- Task ---------------- */

static void lcd_init_step(void)
{
    switch (init_step)
    {
    case 5:                                     // wait 50 ms after power-on
    case 6:
    case 7:  lcd_send_nibble(0x30);        break;    // 8-bit mode, 3 times
    case 8:  lcd_send_nibble(0x20);        break;    // 4-bit mode
    case 9:  lcd_send_cmd(CMD_4BIT_2LINE); break;
    case 10: lcd_send_cmd(CMD_CLEAR);      break;
    case 11: lcd_send_cmd(CMD_ENTRY_MODE); break;
    case 12: lcd_send_cmd(CMD_DISPLAY_ON); break;
    default:                               break;
    }
    init_step++;
}

void lcd_run(void)
{
    if (init_step < INIT_STEPS)
    {
        lcd_init_step();
        return;
    }

    for (int row = 0; row < LCD_ROWS; row++)
    {
        if (memcmp(screen[row], shown[row], LCD_COLS) != 0)
        {
            lcd_send_row(row);
            memcpy(shown[row], screen[row], LCD_COLS);
            return;
        }
    }
}
