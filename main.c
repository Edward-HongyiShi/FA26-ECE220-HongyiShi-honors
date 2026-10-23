#include <stdio.h>
#include <string.h>
#include "functions.h"


int main(){
    State current_state = IDLE;
    int LED_state = 0; //0 for off, 1 for on
    int remaining_time = 0;

    printf("current state: %s\n", current_state == IDLE ? "IDLE" : current_state == RUNNING ? "RUNNING" : current_state == PAUSED ? "PAUSED" : current_state == DONE ? "DONE" : "FAULT");
    display_LED(current_state);
    printf("remaining time: %d seconds\n", remaining_time);

    /*user input MM and SS values to set the timer*/
    int minutes, seconds;
    int validate = 0;
    printf("Enter minutes(MM) and seconds(SS) to set the timer (MM:SS): \n");
    printf("You should enter as 'MM SS', where MM is between 0 and 99, and SS is between 0 and 59.\n");

    if(2!= scanf("%d %d", &minutes, &seconds)){
        printf("Invalid input format. Please enter two integers separated by a space.\n");
        return -1; // Exit the program with an error code
    }

    validate = input_validation(minutes, seconds);

    if(validate == 0){
        return -1; // Exit the program with an error code
    }

    int time_seconds = minutes * 60 + seconds;
    remaining_time = time_seconds;
    int duration = remaining_time; // Store the duration for countdown_timer
    printf("Timer set for %d minutes and %d seconds (%d seconds total).\n", minutes, seconds, time_seconds); //testing code 

    /*user input to control the timer to start RUNNING*/
    char command[20];
    printf("Enter a command:\n ");
    scanf("%19s", command);
    if(strcmp(command, "START") == 0){
        printf("Starting the timer...\n");
        if(current_state != IDLE){
            printf("Timer starting failed. Please ensure the timer is in the IDLE state.\n");
            return -1; 
        }
        if(remaining_time <= 0){
            printf("Timer starting failed. Please set a valid time greater than 0 seconds.\n");
            return -1; 
        }

        current_state = RUNNING;
        printf("current state: %s\n", current_state == IDLE ? "IDLE" : current_state == RUNNING ? "RUNNING" : current_state == PAUSED ? "PAUSED" : current_state == DONE ? "DONE" : "FAULT");//testing code
        display_LED(current_state);

        int countdown_result = countdown_timer(duration);

        if(countdown_result == -1){
        printf("Countdown timer encountered an error.\n");
        return -1; // Exit the program with an error code
        }


    }else{
        printf("Invalid command. Please enter 'START' to begin the timer.\n");
        return -1; // may change to allow user to re-enter command instead of exiting the program
    }

 
    current_state = DONE;
    printf("current state: %s\n", current_state == IDLE ? "IDLE" : current_state == RUNNING ? "RUNNING" : current_state == PAUSED ? "PAUSED" : current_state == DONE ? "DONE" : "FAULT");
    display_LED(current_state);

    current_state = IDLE;
    printf("current state: %s\n", current_state == IDLE ? "IDLE" : current_state == RUNNING ? "RUNNING" : current_state == PAUSED ? "PAUSED" : current_state == DONE ? "DONE" : "FAULT");


    return 0;

}