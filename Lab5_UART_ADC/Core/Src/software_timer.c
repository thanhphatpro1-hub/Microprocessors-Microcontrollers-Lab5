/*
 * software_timer.c
 *
 *  Created on: Nov 25, 2026
 *      Author: Admin
 */


#include "software_timer.h"

#define TIMER_CYCLE 10

int timer0_counter = 0;
int timer0_flag = 0;

int timer1_counter = 0;
int timer1_flag = 0;

void setTimer0(int duration) {
    timer0_counter = duration / TIMER_CYCLE;
    timer0_flag = 0;
}

void setTimer1(int duration) {
    timer1_counter = duration / TIMER_CYCLE;
    timer1_flag = 0;
}

void timerRun(void) {
    if (timer0_counter > 0) {
        timer0_counter--;
        if (timer0_counter <= 0) {
            timer0_flag = 1;
        }
    }
    if (timer1_counter > 0) {
        timer1_counter--;
        if (timer1_counter <= 0) {
            timer1_flag = 1;
        }
    }
}
