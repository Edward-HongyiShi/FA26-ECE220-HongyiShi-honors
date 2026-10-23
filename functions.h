#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <poll.h>

typedef enum State {
    IDLE, 
    RUNNING, 
    PAUSED, 
    DONE, 
    FAULT} State;

int input_validation(int MM, int SS);

int is_led_on(State current_state);
void display_LED(State current_state);

#endif