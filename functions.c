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
