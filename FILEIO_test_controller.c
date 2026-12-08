#include "functions.h"
#include <stdio.h>
#include <string.h>

#define MAX_TICK_SECONDS 10000
#define MAX_SINGLE_TICK 5999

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

/* run_tests: execute all tests in the input file and write results to the report file */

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
    if(ferror(input_file)){
        fprintf(report_file, "SCRIPT ERROR: input read failed.\n");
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
        return execute_tick(line, line_number, controlling, test_now, report_file, outcome);
    }
    if(strcmp(operation, "CHECK") == 0){
        return execute_check(line, line_number, controlling, test_now, report_file, outcome);
    }
    return process_command(controlling, line, test_now);

}


/* execute_tick: handle TICK command and update the timer accordingly by advancing the simulated time
   return 0: command processed successfully
   return -1: script error occured. INvalid command or tick value */

static int execute_tick(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome){
    char operation[20];
    char extra;
    int seconds;

    int count = sscanf(line, "%19s %d %c", operation, &seconds, &extra);
    if(count != 2){
        fprintf(report_file, "Line %d: SCRIPT ERROR. Use TICK seconds.\n", line_number);
        outcome->script_error++;
        return -1;
    }
    if(seconds < 0 || seconds > MAX_TICK_SECONDS){
        fprintf(report_file, "Line %d: SCRIPT ERROR: TICK must be between 0 and %d secomds.\n", line_number, MAX_TICK_SECONDS);
        outcome->script_error++;
        return -1;
    }
    test_now->tv_sec = test_now->tv_sec + seconds;
    update_time_at(controlling, test_now);

    return 0;

}


/* execute_check: handle CHECK command and compare the timer controller's state, remaining seconds and LED status
 * with expected values 
 * Write PASS or FAIL to the report file and expected and actual values 
 * return 0: command processed successfully
 * return -1: script error occured. Invalid command or check value */

static int execute_check(const char *line, int line_number, Controller *controlling, struct timespec *test_now, FILE *report_file, Test_outcome *outcome){
    char operation[20];
    char expected_state[20];
    char expected_led[10];
    char extra;
    int expected_seconds;

    int count = sscanf(line, "%19s %19s %d %9s %c", operation, expected_state, &expected_seconds, expected_led, &extra);

    if(count != 4){
        fprintf(report_file, "Line %d: SCRIPT ERROR: Use CHECK state seconds ON/OFF\n", line_number);
        outcome->script_error++;
        return -1;
    }

    int valid_state;
    if(strcmp(expected_state, "IDLE") == 0 ||
    strcmp(expected_state, "PAUSED") ==0 ||
    strcmp(expected_state, "RUNNING") == 0||
    strcmp(expected_state, "DONE") == 0 ||
    strcmp(expected_state, "FAULT") ==0){
        valid_state = 1;
    }else{
        valid_state = 0;
    }

    int valid_led;
    if(strcmp(expected_led, "ON") == 0 ||strcmp(expected_led, "OFF") == 0){
        valid_led = 1;
    }else{
        valid_led = 0;
    }
    
    int script_error;
    if(valid_state == 0 || valid_led == 0 || expected_seconds < 0 ||expected_seconds > MAX_SINGLE_TICK){
        fprintf(report_file, "Line %d: SCRIPT ERROR: Invalid CHECK commands.\n", line_number);
        outcome->script_error++;
        return -1;
    }

    const char *actual_state = state_names(controlling->current_state);

    const char *actual_led;
    if(controlling->current_state == RUNNING){
        actual_led= "ON";
    }else{
        actual_led = "OFF";
    }

    int success;
    if(strcmp(actual_state, expected_state) == 0 && controlling->remaining_seconds == expected_seconds && strcmp(actual_led, expected_led) == 0){
        success = 1;
    }else{
        success = 0;
    }

    if(success == 1){
        outcome->passed++;
    }else{
        outcome->failed++;
    }
    fprintf(report_file, "Line %d: %s\n", line_number, success ? "PASS": "FAIL");
    fprintf(report_file, "Expected: %s %d %s\n", expected_state, expected_seconds, expected_led);
    fprintf(report_file, "Actual: %s %d %s\n", actual_state, controlling->remaining_seconds, actual_led);

    return 0;

}

