#include <stdio.h>

// Function to implement Extended Euclidean Algorithm
int extendedEuclidean(int a, int b, int *x, int *y) {
    // Base Case
    if (a == 0) {
        *x = 0;
        *y = 1;
        return b;
    }

    int x1, y1; // To store results of recursive call
    int gcd = extendedEuclidean(b % a, a, &x1, &y1);

    // Update x and y using results of recursive call
    *x = y1 - (b / a) * x1;
    *y = x1;

    return gcd;
}

int main() {
    int a, b, x, y;

    // Input two numbers
    printf("Enter two numbers a and b: ");
    scanf("%d %d", &a, &b);

    // Call the extended Euclidean algorithm
    int gcd = extendedEuclidean(a, b, &x, &y);

    // Output the results
    printf("GCD of %d and %d is: %d\n", a, b, gcd);
    printf("Coefficients x and y are: %d and %d\n", x, y);

    return 0;
}

