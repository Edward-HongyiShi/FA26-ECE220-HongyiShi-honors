#include <stdio.h>
#include <string.h>
#include "functions.h"


int main(){
    Controller timer_controller = {    
        .current_state = IDLE,
        .remaining_seconds = 0,
        .segment_duration = 0,
        .segment_start = {0, 0}
    };

    const char *state_names[] = {"IDLE", "RUNNING", "PAUSED", "DONE", "FAULT"};

    printf("current state: %s\n", state_names[timer_controller.current_state]);
    display_LED(timer_controller.current_state);
    printf("remaining time: %d seconds\n", timer_controller.remaining_seconds);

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
    timer_controller.remaining_seconds = time_seconds;
    int duration = timer_controller.remaining_seconds; // Store the duration for countdown_timer
    printf("Timer set for %d minutes and %d seconds (%d seconds total).\n", minutes, seconds, time_seconds); //testing code 

    char command[100];
    int quit = 0;
    printf("Enter commands to control the timer (START, PAUSE, RESUME, RESET, QUIT):\n");

    while(quit == 0){
        /*save state and remaining time for comparison at the end*/ 
        State previous_state = timer_controller.current_state;
        int previous_remaining = timer_controller.remaining_seconds;


        /* wait for input and return every 100ms */
        int ready = wait_for_command(); 

        if (ready == -1){
            printf("Error occured with terminal input.\n");
            break; // Exit the loop on error
        }
        
        /* if command is ready, call update_time for checking update conditions and updating the timer */
        if(update_time(&timer_controller) == -1){
            timer_controller.current_state = FAULT;
        }
        
        /* if command is ready, read and process it */
        if(ready == 1){
            int input_result = read_command(command, sizeof(command));

            if(input_result == 0){
                break; // No command ready, exit the loop
            }
            if(input_result == 1){
                quit = process_command(&timer_controller, command);
            }
        }

        /* if state or remaining time has changed, display the updated information */
        if(previous_state != timer_controller.current_state ){
            printf("current state: %s\n", state_names[timer_controller.current_state]);
            display_LED(timer_controller.current_state);
        }
        if(previous_remaining != timer_controller.remaining_seconds){
            printf("remaining time: %02d:%02d\n", 
                timer_controller.remaining_seconds / 60, 
                timer_controller.remaining_seconds % 60);
        }
    }
    printf("LED: OFF\n");
    return 0;

}