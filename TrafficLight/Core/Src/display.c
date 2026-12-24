/*
 * display.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "display.h"
#include "global.h"
#include "lcd.h"
#include "dht20.h"

// "R5 G3 Y2"
static void show_times(int red, int green, int yellow)
{
    lcd_print_string("R");
    lcd_print_number(red);
    lcd_print_string(" G");
    lcd_print_number(green);
    lcd_print_string(" Y");
    lcd_print_number(yellow);
}

// Row 1: "T:27C H:65%"
static void show_environment(void)
{
    lcd_set_cursor(1, 0);
    lcd_print_string("T:");

    int temperature = dht20_get_temperature();     // x10
    if (temperature < 0)
    {
        lcd_print_string("-");
        temperature = -temperature;
    }
    lcd_print_number(temperature / 10);
    lcd_print_string(".");
    lcd_print_number(temperature % 10);

    lcd_print_string("C H:");
    lcd_print_number(dht20_get_humidity());
    lcd_print_string("%");
}

void display_run(void)
{
    lcd_clear();

    if (status <= AUTO_YELLOW1_RED2)                // automatic
    {
        lcd_print_string("AUTO ");
        show_times(time_red, time_green, time_yellow);
        show_environment();
    }
    else if (status <= MAN_YELLOW1_RED2)            // manual
    {
        lcd_print_string("MANUAL");
        show_environment();
    }
    else                                            // tuning
    {
        if (status == TUNE_GREEN)
        {
            lcd_print_string("SET GREEN: ");
            lcd_print_number(tune_green);
        }
        else if (status == TUNE_YELLOW)
        {
            lcd_print_string("SET YELLOW: ");
            lcd_print_number(tune_yellow);
        }
        else
        {
            lcd_print_string("SET RED: ");
            lcd_print_number(tune_red);
        }

        lcd_set_cursor(1, 0);
        if (tune_message == TUNE_MSG_SAVED)
        {
            lcd_print_string("SAVED");
        }
        else if (tune_message == TUNE_MSG_ERROR)
        {
            lcd_print_string("ERROR: R != G+Y");
        }
        else
        {
            show_times(tune_red, tune_green, tune_yellow);
        }
    }
}
