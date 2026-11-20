#include "functions.h"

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

int is_led_on(State current_state){
    if(current_state == RUNNING){
        return 1; // LED is ON
    } else {
        return 0; // LED is OFF
    }
}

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
    time_t elapsed = now_time.tv_sec - controlling->segment_start.tv_sec;
    if(now_time.tv_nsec < controlling->segment_start.tv_nsec){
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
    
    return 0; // Return success
}
