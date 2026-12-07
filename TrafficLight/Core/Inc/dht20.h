/*
 * dht20.h
 *
 *  Created on: Dec 5, 2026
 *      Author: Gia Bao
 */

#ifndef DHT20_H
#define DHT20_H

// DHT20 sensor, I2C address 0x38

// Scheduler task, every 2 s: start a measurement,
// a one-shot task reads the result 80 ms later
void dht20_run(void);

int dht20_get_temperature(void);    // degrees C
int dht20_get_humidity(void);       // percent

#endif /* DHT20_H */
