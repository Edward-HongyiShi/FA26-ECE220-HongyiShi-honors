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

int countdown_timer(int duration){
    struct timespec start_time;
    struct timespec now_time;
    
    int remaining_time = duration;
    int get_start = clock_gettime(CLOCK_MONOTONIC, &start_time);
    if (get_start != 0) {
        perror("clock_gettime failed");
        return -1; // Return an error code
    }
    while (remaining_time > 0) {
        int get_now = clock_gettime(CLOCK_MONOTONIC, &now_time);
        if (get_now != 0) {
            perror("clock_gettime failed");
            return -1; 
        }
        remaining_time = duration - (now_time.tv_sec - start_time.tv_sec);
        printf("Remaining time: %02d: %02d\n", remaining_time/60, remaining_time%60);
        sleep(1); // Sleep for 1 second
    }
    printf("Countdown complete!\n");
    return 0; // Return success
}
