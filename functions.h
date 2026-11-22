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

typedef struct Controller{
    State current_state;
    int remaining_seconds;
    int segment_duration;
    struct timespec segment_start;
} Controller;

int input_validation(int MM, int SS);

int is_led_on(State current_state);

void display_LED(State current_state);

int update_time(Controller *controlling);

int wait_for_command(); 

int read_command(char *command, int command_size); 

// not built yet: return 1: command processed successfully, 0: not allowed at this state, -1: error occurred
int start_counter(Controller *controlling);
int pause_counter(Controller *controlling);
int resume_counter(Controller *controlling);

void reset_counter(Controller *controlling, int duration);

int process_command(Controller *controlling, const char *command);



#endif