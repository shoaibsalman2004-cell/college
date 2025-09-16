#include <stdio.h>
#include <math.h>

// Function to compute the Extended Euclidean Algorithm
long int ext_euclidean(long int m, long int b) {
    long int a1 = 1, a2 = 0, a3 = m;
    long int b1 = 0, b2 = 1, b3 = b;
    long int q, t1, t2, t3;

    while (1) {
        if (b3 == 0) return 0; // No inverse
        if (b3 == 1) {
            if (b2 < 0) b2 += m; // Make sure the result is positive
            return b2;
        }
        q = a3 / b3;
        t1 = a1 - (q * b1);
        t2 = a2 - (q * b2);
        t3 = a3 - (q * b3);
        a1 = b1; a2 = b2; a3 = b3;
        b1 = t1; b2 = t2; b3 = t3;
    }
}

// Function to perform modular exponentiation
long int power(long int a, long int j, long int c) {
    long int f = 1;
    int i = 1;
    for ( i <= j; i++) {
        f = (f * a) % c;
    }
    return f; // No need for extra mod operation at the end
}

int main() {
    long int p, q, g, x, hm, k, y, r, s, s1, w, u1, u2, v, v1, v2, v3;

    // Input values
    printf("Enter the value of p: ");
    scanf("%ld", &p);
    printf("Enter the value of q: ");
    scanf("%ld", &q);
    printf("Enter the value of g: ");
    scanf("%ld", &g);
    printf("Enter the value of x (private key): ");
    scanf("%ld", &x);
    printf("Enter the value of hm (message hash): ");
    scanf("%ld", &hm);
    printf("Enter the value of k (random value): ");
    scanf("%ld", &k);

    // Calculate public key y
    y = power(g, x, p);
    printf("\nValue of y (public key): %ld\n", y);

    // Calculate signature components
    r = power(g, k, p) % q;
    printf("Value of r: %ld\n", r);

    long int s_inverse = ext_euclidean(q, k);
    if (s_inverse == 0) {
        printf("Inverse does not exist, choose a different k.\n");
        return 1;
    }

    s1 = (hm + (x * r)) % q;
    s = (s_inverse * s1) % q;
    printf("Value of s: %ld\n", s);

    // Verify the signature
    w = ext_euclidean(q, s);
    printf("Signature (r, s): %ld %ld\n", r, s);
    printf("Value of w (inverse of s): %ld\n", w);

    u1 = (hm * w) % q;
    printf("Value of u1: %ld\n", u1);
    u2 = (r * w) % q;
    printf("Value of u2: %ld\n", u2);

    v = power(g, u1, p);
    v1 = power(y, u2, p);
    v2 = (v * v1) % p;
    v3 = v2 % q;

    printf("Value of v: %ld\n", v3);

    return 0;
}
