#include <stdio.h>
#include <string.h>

int get_step_count(char pattern[], char input[]){
    int pos = 1;
    int steps = 1;

    int input_length = strlen(input);
    int pattern_length = strlen(pattern);

    for(int i = 0; i < input_length; i++){
        //printf("Traveling to %c, last position: %d\n", input[i], pos);
        while(true){
            if(pos >= pattern_length){
                pos = 0;
            }

            if(input[i] == pattern[pos]){
                break;
            }
            else{
                steps++;
                pos++;
            }
        }

        if(i != input_length - 1){
            pos++;
            steps++;
        }
    }

    return steps;
}

typedef struct{
    char character;
    int position;
} Waypoint;

Waypoint farthest_waypoint(char pattern[], char input[]){
    int input_length = strlen(input);
    int pattern_length = strlen(pattern);

    int most_steps = 0;
    Waypoint waypoint;

    for(int i = 0; i < input_length; i++){
        int steps = 0;
        for(int j = 0; j < pattern_length; j++){
            //printf("Character %c checked against %c\n", input[i], pattern[j]);
            steps++;
            if(input[i] == pattern[j]){
                if(input[i] == 'r'){
                    steps = __INT_MAX__;
                }
                if(steps > most_steps){
                    most_steps = steps;
                    waypoint.position = i;
                    waypoint.character = input[i];
                }
            }
        }
    }

    return waypoint;
}

int main(){
    FILE *fptr;
    char pattern[] = "roygbv";
    char input[2048];

    fptr = fopen("input.txt", "r");
    fgets(input, 2048, fptr);

    printf("Part One:\n");
    printf("Robot took %d steps\n", get_step_count(pattern, input));

    int input_length = strlen(input);
    char rearranged_input[input_length];

    for(int i = 0; i < input_length; i++){
        Waypoint waypoint = farthest_waypoint(pattern, input);
        rearranged_input[i] = waypoint.character;
        memmove(&input[waypoint.position], &input[waypoint.position + 1], strlen(input) - waypoint.position);
    }
    // Fucking null terminated strings
    rearranged_input[input_length] = '\0';

    printf("Part Two:\n");
    printf("Robot took %d steps\n", get_step_count(pattern, rearranged_input));

    fclose(fptr);

    return 0;
}