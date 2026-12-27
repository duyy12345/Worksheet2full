#include "functions.h"

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int sum_of_four(int a, int b, int c, int d){
    return a + b + c + d;
}

int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int gcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;

    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}
