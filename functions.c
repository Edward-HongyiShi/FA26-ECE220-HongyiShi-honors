#include "functions.h"
#include <string.h>
#include <errno.h>


/* input_validation: check whether the input values for minutes and seconds are valid 
 * return 1 if valid, 0 if invalid */
int input_validation(int MM, int SS){
    if(MM < 0 || MM > 99){
        printf("Invalid input for minutes. Please enter a value between 0 and 99.\n");
        return 0;
    }
    if(SS < 0 || SS > 59){
        printf("Invalid input for seconds. Please enter a value between 0 and 59.\n");
        return 0;
    }
    return 1; // Input is valid
}


/* is_led_on: Check if the LED should be on based on the current state
 * return 1 if LED should be ON, 0 if LED should be OFF */
int is_led_on(State current_state){
    if(current_state == RUNNING){
        return 1; // LED should be ON
    } else {
        return 0; // LED should be OFF
    }
}

/* display_LED: Display the current state of the LED */
void display_LED(State current_state){
    if(is_led_on(current_state)){
        printf("LED is ON\n");
    } else {
        printf("LED is OFF\n");
    }
}

/* Update_time: Updates the timer based on the current state and time 
 * return 0 on successfully updating, -1 on error */
int update_time(Controller *controlling){
    struct timespec now_time;
    if(controlling->current_state != RUNNING){
        return 0; // No update needed if not running
    }
    if(clock_gettime(CLOCK_MONOTONIC, &now_time) == -1){
        perror("clock_gettime failed");
        return -1; // Error occurred
    }

    update_time_at(controlling, &now_time);
    
    return 0; // Return success
}

/* Update_time_at: Update the timer at a specific time */
void update_time_at(Controller *controlling, struct timespec *now_time){
    if(controlling->current_state != RUNNING){
        return; // No update needed if not running
    }
    time_t elapsed = now_time->tv_sec - controlling->segment_start.tv_sec;
    if(now_time->tv_nsec < controlling->segment_start.tv_nsec){
        elapsed--; // Adjust for nanosecond rollover
    }
    if(elapsed >= controlling->segment_duration){
        controlling->remaining_seconds = 0;
        controlling->current_state = DONE;
    }
    else{
        controlling->remaining_seconds = controlling->segment_duration - elapsed;
        controlling->current_state = RUNNING;
    }
}

/* wait_for_command: Waits for a command from the user
 * return 1: command ready, 0: no command ready within 100ms, -1: error occurred */
int wait_for_command(){
    struct pollfd keyboard_poll = {
        .fd = STDIN_FILENO,
        .events = POLLIN,
        .revents = 0
    };
    int ready = poll(&keyboard_poll, 1, 100); // Wait for 100ms

    if(ready == -1){ // check poll failed
        if(errno == EINTR){
            return 0; // Interrupted by signal, no command ready
        }
        perror("poll failed");
        return -1; // Error occurred
    }

    if(ready == 0){ 
        return 0; // No command ready within 100ms
    }

    if(keyboard_poll.revents & POLLIN){ 
        return 1; // Command is ready
    }

    if(keyboard_poll.revents & (POLLERR | POLLHUP | POLLNVAL)){
        fprintf(stderr, "Terminal input error occurred.\n");
        return -1; // Error occurred
    }

    return 0; // No command ready

}

/* read_command: Read a command from the user 
 * return 1: A non-empty command was read; 0: Did not read a command; -1: Read error, empty command or command too long */
 int read_command(char *command, int command_size){

    if(fgets(command, command_size, stdin) == NULL){
        if(ferror(stdin)){
            perror("fgets failed");
            return -1; // Error occurred while reading
        }
        return 0; // No command ready
    }
    // Remove newline character if present
    size_t end = strcspn(command, "\n");
    if(command[end] == '\n'){
        command[end] = '\0'; // Replace newline with null terminator
    }
    else if(!feof(stdin)){
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF){
        }; // Clear the input buffer
        command[0] = '\0'; // Completely clear the command if it was too long
        printf("Command is too long.\n");
        return -1;
    }
    if(command[0] == '\0'){
        printf("Please enter a command.\n");
        return -1; // No command ready
    }

    return 1; // Command read successfully
}


/* process_command: Process a command from the user
 * return 1: command processed is QUIT; 0: Other conditions; */
int process_command(Controller *controlling, const char *command, struct timespec *test_time){
    int result;

    if(strcmp(command, "QUIT") == 0){
        return 1; // User wants to exit
    }
    else if(strcmp(command, "START") == 0){
        if(test_time == NULL){
            result = start_counter(controlling);
        }else{
            result = start_counter_at(controlling, test_time);
        }
    }
    else if(strcmp(command, "PAUSE") == 0){
        result = pause_counter(controlling);
    }
    else if(strcmp(command, "RESUME") == 0){
        if(test_time == NULL){
            result = resume_counter(controlling);
        }else{
            result = resume_counter_at(controlling, test_time);
        }
    }
    else if(strcmp(command, "RESET") == 0){
        if(controlling->current_state == FAULT || controlling->current_state == PAUSED || controlling->current_state == DONE){
            reset_counter(controlling, controlling->segment_duration);
        }else{
            printf("RESET is only allowed in RUNNING, PAUSED, or DONE states.\n");
            return 0; // Continue running
        }
        return 0;
    }
    else if(strncmp(command, "SET ", 4) == 0){
        int MM, SS;
        if(controlling->current_state != IDLE){
            printf("SET command is only allowed in IDLE state.\n");
            return 0; // Continue running
        }
        if(2 != sscanf(command + 4, "%d %d", &MM, &SS)){
            printf("Invalid SET command format. Use: SET MM SS\n");
            return 0; // Continue running
        }
        if(!input_validation(MM, SS)){
            printf("Invalid time values. Please enter minutes (0-99) and seconds (0-59).\n");
            return 0;
        }
        controlling->remaining_seconds = MM * 60 + SS;
        printf("Time set to %02d:%02d.\n", MM, SS);
        return 0;
    }
    /* Test only command(not open to users):
     * Simulate a FAULT state while running*/
    else if(strcmp(command, "FAULTING") == 0){
        if(controlling->current_state == RUNNING || controlling->current_state == PAUSED){
            controlling->current_state = FAULT;
            printf("Simulating fault state.\n");
        }else{
            printf("FAULT command is only allowed in RUNNING or PAUSED states.\n");
        }
        return 0; // Continue running
    }
    else{
        printf("Unknown command.\n");
        return 0; // Continue running
    }

    // check whether unallowed command is used or timing error occurs
    // and give feedback to user
    if(result == 0){
        printf("Command is not allowed in the current state.\n");
    }else if(result == -1){
        controlling->current_state = FAULT;
        printf("Timing error occured. Controller entered FAULT state.\n");
    }

    return 0; 
}

/* start_counter: Start the counter
 * return 1: Counter started successfully; 0: Not allowed to start at current state; -1: get_time error occurred */
int start_counter(Controller *controlling){
    if(controlling->current_state != IDLE || controlling->remaining_seconds <= 0){
        printf("START command is only allowed in IDLE state with a positive remaining time.\n");
        return 0; 
    }

    struct timespec now_time;

    if(clock_gettime(CLOCK_MONOTONIC, &now_time) == -1){
        perror("clock_gettime failed");
        return -1; 
    }

    return start_counter_at(controlling, &now_time);
}

/* start_counter_at: Start the counter at a specific time
 * return 1: Counter started successfully; 0: Not allowed to start at current state; -1: get_time error occurred */
int start_counter_at(Controller *controlling, struct timespec *now_time){
    if(controlling->current_state != IDLE || controlling->remaining_seconds <= 0){
        printf("START command is only allowed in IDLE state with a positive remaining time.\n");
        return 0; 
    }
    controlling->segment_start = *now_time;
    controlling->segment_duration = controlling->remaining_seconds;
    controlling->current_state = RUNNING;
    return 1;
}


/* pause_counter: Pause the counter
 * return 1: Counter paused successfully; 0: Not allowed to pause at current state */
int pause_counter(Controller *controlling){
    if(controlling->current_state != RUNNING){
        printf("PAUSE command is only allowed in RUNNING state.\n");
        return 0; 
    }
    controlling->current_state = PAUSED;
    return 1;
}


/* resume_counter: Resume the counter
 * return 1: Counter resumed successfully; 0: Not allowed to resume at current state; -1: get_time error occurred */
int resume_counter(Controller *controlling){
        if(controlling->current_state != PAUSED){
            printf("RESUME command is only allowed in PAUSED state.\n");
        return 0; 
    }
    struct timespec now_time;
    if(clock_gettime(CLOCK_MONOTONIC, &now_time) == -1){
        perror("clock_gettime failed");
        controlling->current_state = FAULT;
        return -1; 
    }
    return resume_counter_at(controlling, &now_time);
}

int resume_counter_at(Controller *controlling, struct timespec *now_time){
    if(controlling->current_state != PAUSED){
        printf("RESUME command is only allowed in PAUSED state.\n");
        return 0; 
    }
    controlling->segment_start = *now_time;
    controlling->segment_duration = controlling->remaining_seconds;
    controlling->current_state = RUNNING;
    return 1;
}

/* reset_counter: Reset the counter
 * return: None */
void reset_counter(Controller *controlling, int duration){
    controlling->current_state = IDLE;
    controlling->remaining_seconds = 0;
    controlling->segment_duration = 0;
    controlling->segment_start.tv_sec = 0;
    controlling->segment_start.tv_nsec = 0;
}


