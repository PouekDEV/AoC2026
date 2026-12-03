#include <stdio.h>

typedef struct{
    int number;
    int encounters;
} Number;

int main(){
    FILE *fptr;
    char contents[4];
    int numbers[1024] = {0};

    fptr = fopen("input.txt", "r");

    while(fgets(contents, 4, fptr)){
        int i;
        sscanf(contents, "%d", &i);
        //printf("%d\n", i);
        numbers[i] = numbers[i] += 1;
    }

    Number f, s, t;

    for(int i = 0; i < 1024; i++){
        int temp = numbers[i];

        if(temp > f.encounters){
            t = s;
            s = f;
            f.number = i;
            f.encounters = numbers[i];
        }
        else if(temp > s.encounters){
            t = s;
            s.number = i;
            s.encounters = numbers[i];
        }
        else if(temp > t.encounters){
            t.number = i;
            t.encounters = numbers[i];
        }
    }

    int result = f.number * s.number * t.number;

    printf("Part One:\n");
    printf("F: %d, S: %d, T: %d\n", f.number, s.number, t.number);
    printf("Result: %d\n", result);

    f.number, s.number, t.number = 0;
    f.encounters, s.encounters, t.encounters = 0;

    for(int i = 0; i < 1024; i++){
        int temp = numbers[i];
        if(temp != 0) {
            if(temp <= f.encounters){
                t = s;
                s = f;
                f.number = i;
                f.encounters = numbers[i];
            }
            else if(temp <= s.encounters){
                t = s;
                s.number = i;
                s.encounters = numbers[i];
            }
            else if(temp <= t.encounters){
                t.number = i;
                t.encounters = numbers[i];
            }
        }
    }

    result = f.number * s.number * t.number;

    printf("Part Two:\n");
    printf("F: %d, S: %d, T: %d\n", f.number, s.number, t.number);
    printf("Result: %d\n", result);

    fclose(fptr);

    return 0;
}