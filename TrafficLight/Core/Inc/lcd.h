/*
 * lcd.h
 *
 *  Created on: Dec 5, 2026
 *      Author: Gia Bao
 */

#ifndef LCD_H
#define LCD_H

// 16x2 LCD with a PCF8574 I2C chip, address 0x21.
// The print functions only write to a screen buffer in RAM,
// lcd_run() sends the changed rows to the LCD.

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(int row, int col);
void lcd_print_string(const char *text);
void lcd_print_number(int number);

// Scheduler task, every tick
void lcd_run(void);

#endif /* LCD_H */
