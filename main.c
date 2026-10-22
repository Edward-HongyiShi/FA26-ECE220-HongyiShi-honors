#include <stdio.h>
#include "functions.h"

enum State {IDLE, RUNNING, PAUSED, DONE, FAULT};

int main(){
    enum State current_state = IDLE;
    int LED_state = 0; //0 for off, 1 for on
    int remaining_time = 0;

    printf("current state: %s\n", current_state == IDLE ? "IDLE" : current_state == RUNNING ? "RUNNING" : current_state == PAUSED ? "PAUSED" : current_state == DONE ? "DONE" : "FAULT");
    printf("LED state: %s\n", LED_state == 0 ? "OFF" : "ON");
    printf("remaining time: %d seconds\n", remaining_time);

    /*user input MM and SS values to set the timer*/
    int minutes, seconds;
    int validate = 0;
    printf("Enter minutes(MM) and seconds(SS) to set the timer (MM:SS): \n");
    printf("You should enter as 'MM SS', where MM is between 0 and 99, and SS is between 0 and 59.\n");
    scanf("%d %d", &minutes, &seconds);

    if(2!= scanf("%d %d", &minutes, &seconds)){
        printf("Invalid input format. Please enter two integers separated by a space.\n");
        return -1; // Exit the program with an error code
    }

    validate = input_validation(minutes, seconds);

    if(validate == 0){
        return -1; // Exit the program with an error code
    }

    int time_seconds = minutes * 60 + seconds;

    printf("Timer set for %d minutes and %d seconds (%d seconds total).\n", minutes, seconds, time_seconds);


    return 0;

}