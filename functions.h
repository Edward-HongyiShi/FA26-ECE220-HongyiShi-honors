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

int wait_for_command(); // not built yet: return 1: command ready, 0: no command ready within 100ms, -1: error occurred

int read_command(char *command, size_t command_size); // not built yet: return 1: command read successfully, 0: no command ready, -1: error occurred

// not built yet: return 1: command processed successfully, 0: not allowed at this state, -1: error occurred
int start_countdown(Controller *controlling);
int pause_countdown(Controller *controlling);
int resume_countdown(Controller *controlling);

void reset_countdown(Controller *controlling, int duration);

int process_command(Controller *controlling, const char *command);// not built yet: return 1: user exit, 0: continue to run the code



#endif