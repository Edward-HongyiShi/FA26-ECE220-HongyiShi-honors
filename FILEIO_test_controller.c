#include "functions.h"
#include <stdio.h>
#include <string.h>

#define MAX_TICK_SECONDS 4999

typedef struct{
    int passed;
    int failed;
    int script_error;
}Test_outcome;

static const char *state_names(State state);

void run_tests(FILE *input_file, FILE *report_file, Test_outcome *outcome);

static int execute_test_line(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome);

static int execute_tick(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome);

static int execute_check(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome);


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

void run_tests(FILE *input_file, FILE *report_file, Test_outcome *outcome){
    char line[256];
    int line_number = 0;
    Controller controlling = {
        .current_state = IDLE,
        .remaining_seconds = 0,
        .segment_duration = 0,
        .segment_start = {0, 0}
    };
    struct timespec test_now = {0, 0};

    while(fgets(line, sizeof(line), input_file) != NULL){
        line_number++;
        size_t end = strcspn(line, "\n");

        if(line[end] != '\n' && !feof(input_file)){
            fprintf(report_file, "Line %d: Line too long.\n", line_number);
            outcome->script_error++;
            break;
        }

        line[end] = '\0'; // change '\n' to '\0' for comparison

        int result = execute_test_line(line, line_number, &controlling, &test_now, report_file, outcome);

        if(result != 0){
            break;
        }
    }
    if(ferror(input)){
        fprintf(report, "SCRIPT ERROR: input read failed.\n");
        outcome->script_error++;
    }
}

/* execute_test_line: executing commands for each line in the test file and write results into report file
 * return 0: continue reading next time
 * return 1: QUIT is read
 * return -1: script error occured. Stop reading commands */
static int execute_test_line(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome){
    char operation[20];
    // skip a blank new line
    if(1 != sscanf(line, "%19s", operation)){
        return 0;
    }
    if(operation[0] == '#'){
        return 0;
    }
    if(strcmp(operation, "TICK") == 0){
        return execute_test_tick(line, line_number, &controlling, &test_now, report_file, outcome);
    }
    if(strcmo(operation, "CHECK") == 0){
        return execute_test_check(line, line_number, &controlling, &test_now, report_file, outcome);
    }
    return process_command(&controlling, line, &test_now);

}


static int execute_tick(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome){


}


static int execute_check(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome){

    
}

