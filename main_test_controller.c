#include "functions.h"
#include <stdio.h>
#include <string.h>

#define MAX_TICK_SECONDS 4999

typedef struct{
    int passed;
    int failed;
    int script_error;
}Test_outcome;

void run_tests(FILE *input_file, FILE *report_file, Test_outcome *outcome);


static const char *state_names(State state){
    switch(state){
        case IDLE: return "IDLE";
        case RUNNING: return "RUNNING";
        case PAUSED: return "PAUSED";
        case DONE: return "DONE";
        case FAULT: return "FAULT";
        default: return "UNKNOWN";
    }
}

int main(int argc, char *argv[])
{
    if(argc != 3){
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    if(strcmp(argv[1], argv[2]) == 0){
        printf("Input and output files must be different.\n");
        return 1;
    }
    
    FILE *input_file = fopen(argv[1], "r");
    if(input_file == NULL){
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *report_file = fopen(argv[2], "w");
    if(report_file == NULL){
        printf("Error opening report file: %s\n", argv[2]);
        fclose(input_file);
        return 1;  
    }

    Test_outcome outcome = {0, 0, 0};
    run_tests(input_file, report_file, &outcome);

    fclose(input_file);
    fclose(report_file);

    return 0;
}

