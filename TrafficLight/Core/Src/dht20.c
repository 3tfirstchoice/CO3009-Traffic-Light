/*
 * dht20.c
 *
 *  Created on: Dec 5, 2026
 *      Author: Gia Bao
 */

#include "dht20.h"
#include "main.h"
#include "scheduler.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDRESS   (0x38 << 1)
#define MEASURE_TICKS   8               // 80 ms measuring time
#define STATUS_BUSY     0x80
#define FULL_SCALE      1048576         // 2^20

static int temperature = 0;
static int humidity = 0;

static void dht20_read_result(void)
{
    // data[0] = status, data[1-5] = humidity and temperature, data[6] = CRC
    uint8_t data[7];

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, data, 7, 5) != HAL_OK)
    {
        return;                         // keep the old values
    }
    if (data[0] & STATUS_BUSY)
    {
        return;
    }

    // Humidity: 20 bits = data[1], data[2], high half of data[3]
    uint32_t raw_humidity = data[1];
    raw_humidity = (raw_humidity << 8) | data[2];
    raw_humidity = (raw_humidity << 4) | (data[3] >> 4);

    // Temperature: 20 bits = low half of data[3], data[4], data[5]
    uint32_t raw_temperature = data[3] & 0x0F;
    raw_temperature = (raw_temperature << 8) | data[4];
    raw_temperature = (raw_temperature << 8) | data[5];

    humidity = (int)((raw_humidity * 100 + FULL_SCALE / 2) / FULL_SCALE);
    temperature = (int)((raw_temperature * 2000 + FULL_SCALE / 2) / FULL_SCALE) - 500;
}

// Task, every 2 s
void dht20_run(void)
{
    uint8_t command[3] = { 0xAC, 0x33, 0x00 };     // start a measurement

    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, command, 3, 5) == HAL_OK)
    {
        SCH_Add_Task(dht20_read_result, MEASURE_TICKS, 0);
    }
}

int dht20_get_temperature(void)
{
    return temperature;
}

int dht20_get_humidity(void)
{
    return humidity;
}
