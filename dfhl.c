#include <stdio.h>
#include <math.h>

// Function to calculate (base^exponent) % mod
long long power(long long base, long long exponent, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exponent > 0) {
        if (exponent % 2 == 1) // If exponent is odd, multiply base with result
            result = (result * base) % mod;
        exponent = exponent >> 1; // Divide exponent by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

int main() {
    long long p, g, a, b, A, B, shared_secret_A, shared_secret_B;

    // Step 1: Publicly known values p (prime number) and g (primitive root modulo p)
    printf("Enter a prime number (p): ");
    scanf("%lld", &p);
    printf("Enter a primitive root modulo p (g): ");
    scanf("%lld", &g);

    // Step 2: Private keys a and b (chosen by Alice and Bob, respectively)
    printf("Enter Alice's private key (a): ");
    scanf("%lld", &a);
    printf("Enter Bob's private key (b): ");
    scanf("%lld", &b);

    // Step 3: Alice calculates A = (g^a) % p and sends A to Bob
    A = power(g, a, p);
    printf("Alice sends A = %lld to Bob.\n", A);

    // Step 4: Bob calculates B = (g^b) % p and sends B to Alice
    B = power(g, b, p);
    printf("Bob sends B = %lld to Alice.\n", B);

    // Step 5: Alice and Bob calculate the shared secret
    shared_secret_A = power(B, a, p); // Alice calculates (B^a) % p
    shared_secret_B = power(A, b, p); // Bob calculates (A^b) % p

    // Both shared secrets should be equal
    printf("Shared secret calculated by Alice: %lld\n", shared_secret_A);
    printf("Shared secret calculated by Bob: %lld\n", shared_secret_B);

    if (shared_secret_A == shared_secret_B) {
        printf("Success! The shared secret is: %lld\n", shared_secret_A);
    } else {
        printf("Error: Shared secrets do not match.\n");
    }

    return 0;
}

