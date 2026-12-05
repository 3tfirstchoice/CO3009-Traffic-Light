/*
 * global.h
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#ifndef GLOBAL_H
#define GLOBAL_H

// ---- Button roles (button ids from button.h) ----
#define BUTTON_MODE   BUTTON_1    // change mode: automatic <-> manual
#define BUTTON_NEXT   BUTTON_2    // manual mode: go to the next light state

// ---- Values of status ----
// The name gives the light of road 1, then road 2.
// Automatic and manual use the same 4 pairs, so no state is green on both roads.
#define AUTO_INIT           0
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_YELLOW2   2
#define AUTO_GREEN1_RED2    3
#define AUTO_YELLOW1_RED2   4

#define MAN_RED1_GREEN2     11
#define MAN_RED1_YELLOW2    12
#define MAN_GREEN1_RED2     13
#define MAN_YELLOW1_RED2    14

// Current state; each FSM only acts on its own values
extern int status;

// Durations in seconds. Rule: time_red = time_green + time_yellow,
// because one road stays red while the other goes green then yellow.
extern int time_red;
extern int time_green;
extern int time_yellow;

#endif /* GLOBAL_H */
