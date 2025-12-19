#include "../include/lib.h"
#include <stdlib.h>

// наивный алгоритм
int NOD(int A, int B) {
    A = (A < 0) ? -A : A;
    B = (B < 0) ? -B : B;
    
    int result = 1;
    int limit = (A < B) ? A : B;
    
    for (int i = 1; i <= limit; i++) {
        if (A % i == 0 && B % i == 0) {
            result = i;
        }
    }
    return result;
}

// прямоугольный треугольник
float Area(float A, float B) {
    return (A * B) / 2.0f;
}