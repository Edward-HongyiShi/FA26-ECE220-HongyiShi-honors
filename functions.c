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