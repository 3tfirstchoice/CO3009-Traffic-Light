/*
 * traffic_light.h
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

// Colours for traffic_set()
#define TRAFFIC_OFF      0
#define TRAFFIC_RED      1
#define TRAFFIC_GREEN    2
#define TRAFFIC_YELLOW   3

// road: 1 or 2; colour: TRAFFIC_OFF, TRAFFIC_RED, TRAFFIC_GREEN or TRAFFIC_YELLOW
// Example: traffic_set(1, TRAFFIC_RED);
void traffic_set(int road, int colour);

#endif /* TRAFFIC_LIGHT_H */
