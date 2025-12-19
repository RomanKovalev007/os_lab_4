#include "../include/lib.h"
#include <stdlib.h>

// евклид
int NOD(int A, int B) {
    A = (A < 0) ? -A : A;
    B = (B < 0) ? -B : B;
    
    while (B != 0) {
        int temp = B;
        B = A % B;
        A = temp;
    }
    return A;
}

// прямоугольник
float Area(float A, float B) {
    return A * B;
}