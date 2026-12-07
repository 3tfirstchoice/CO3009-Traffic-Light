/*
 * global.h
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#ifndef GLOBAL_H
#define GLOBAL_H

// Button roles
#define BUTTON_MODE   BUTTON_1      // automatic -> manual -> tuning -> automatic
#define BUTTON_NEXT   BUTTON_2      // manual: next lights, tuning: next light to set
#define BUTTON_SET    BUTTON_3      // tuning: press +1 s, hold -1 s
#define BUTTON_SAVE   BUTTON_4      // tuning: save

// Values of status, name = light of road 1 then road 2
#define AUTO_INIT           0
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_YELLOW2   2
#define AUTO_GREEN1_RED2    3
#define AUTO_YELLOW1_RED2   4

#define MAN_RED1_GREEN2     11
#define MAN_RED1_YELLOW2    12
#define MAN_GREEN1_RED2     13
#define MAN_YELLOW1_RED2    14

#define TUNE_INIT           20
#define TUNE_RED            21
#define TUNE_GREEN          22
#define TUNE_YELLOW         23

// Values of tune_message
#define TUNE_MSG_NONE       0
#define TUNE_MSG_SAVED      1
#define TUNE_MSG_ERROR      2

extern int status;

// Durations in seconds, rule: red = green + yellow
extern int time_red;
extern int time_green;
extern int time_yellow;

// Values being edited in tuning mode
extern int tune_red;
extern int tune_green;
extern int tune_yellow;
extern int tune_message;

#endif /* GLOBAL_H */
