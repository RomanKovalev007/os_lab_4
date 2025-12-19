#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/lib.h"

void print_help() {
    printf("\n input cmd:\n");
    printf("  1 <a> <b> - find nod a and b\n");
    printf("  2 <width> <height> - find rectangle square\n");
    printf("  q - exit\n\n");
}

int main() {
    char input[256];
    char cmd[10];
    int arg1, arg2;
    float farg1, farg2;
    
    
    while (1) {
        print_help();
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "q") == 0) {
            printf("exit\n");
            break;
        }

        if (sscanf(input, "%s", cmd) != 1) {
            printf("error: input error\n");
            continue;
        }
        
        if (strcmp(cmd, "1") == 0) {
            if (sscanf(input, "%*s %d %d", &arg1, &arg2) == 2) {
                printf("NOD(%d, %d) = %d\n", arg1, arg2, NOD(arg1, arg2));
            } else {
                printf("error: input error (<> <a> <b>)\n");
            }
        }

        else if (strcmp(cmd, "2") == 0) {
            if (sscanf(input, "%*s %f %f", &farg1, &farg2) == 2) {
                printf("rectangle square (%.2f x %.2f) = %.2f\n", 
                       farg1, farg2, Area(farg1, farg2));
            } else {
                printf("error: input error (<> <a> <b>)\n");
            }
        }

        else {
            printf("unknown comand\n");
        }
    }
    
    return 0;
}