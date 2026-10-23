#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#define POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <poll.h>
#include <unistd.h>

typedef enum State {
    IDLE, 
    RUNNING, 
    PAUSED, 
    DONE, 
    FAULT
} State;

int input_validation(int MM, int SS);

int is_led_on(State current_state);

void display_LED(State current_state);

int countdown_timer(int duration);

#endif