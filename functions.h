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

void update_time_at(Controller *controlling, struct timespec *now_time);

int wait_for_command(); 

int read_command(char *command, int command_size); 

int start_counter(Controller *controlling);
int start_counter_at(Controller *controlling, struct timespec *start_time);

int pause_counter(Controller *controlling);

int resume_counter(Controller *controlling);
int resume_counter_at(Controller *controlling, struct timespec *now_time);


void reset_counter(Controller *controlling, int duration);

int process_command(Controller *controlling, const char *command, struct timespec *test_time);

static const char *state_names(State state);



#endif