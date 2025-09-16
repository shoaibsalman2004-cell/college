#include <stdio.h>
#include <math.h>

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate (base^exponent) % mod
int modExpo(int base, int exponent, int mod) {
    int result = 1;
    base = base % mod;
    while (exponent > 0) {
        if (exponent % 2 == 1) // If exponent is odd, multiply base with result
            result = (result * base) % mod;
        exponent = exponent >> 1; // Divide exponent by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

// Function to find modular inverse using Extended Euclidean Algorithm
int modInverse(int e, int phi) {
    int t = 0, newT = 1;
    int r = phi, newR = e;
    while (newR != 0) {
        int quotient = r / newR;
        int tempT = t;
        t = newT;
        newT = tempT - quotient * newT;
        
        int tempR = r;
        r = newR;
        newR = tempR - quotient * newR;
    }
    if (t < 0) {
        t += phi;
    }
    return t;
}

int main() {
    int p, q, n, phi, e, d, message, encryptedMessage, decryptedMessage;

    // Step 1: Input two prime numbers p and q
    printf("Enter two prime numbers p and q: ");
    scanf("%d %d", &p, &q);

    // Step 2: Calculate n = p * q and phi = (p - 1) * (q - 1)
    n = p * q;
    phi = (p - 1) * (q - 1);

    // Step 3: Choose an integer e such that 1 < e < phi and gcd(e, phi) = 1
    printf("Enter the public key exponent (e) such that 1 < e < %d and gcd(e, %d) = 1: ", phi, phi);
    scanf("%d", &e);
    
    // Check if e and phi are coprime
    if (gcd(e, phi) != 1) {
        printf("The chosen e does not satisfy the condition gcd(e, phi) = 1. Exiting.\n");
        return -1;
    }

    // Step 4: Calculate the private key d such that (d * e) % phi = 1 (modular inverse of e mod phi)
    d = modInverse(e, phi);

    printf("Public Key: (n = %d, e = %d)\n", n, e);
    printf("Private Key: (n = %d, d = %d)\n", n, d);

    // Step 5: Input the message to be encrypted
    printf("Enter the message to be encrypted (a number < %d): ", n);
    scanf("%d", &message);

    // Step 6: Encryption: ciphertext = (message^e) % n
    encryptedMessage = modExpo(message, e, n);
    printf("Encrypted Message: %d\n", encryptedMessage);

    // Step 7: Decryption: plaintext = (ciphertext^d) % n
    decryptedMessage = modExpo(encryptedMessage, d, n);
    printf("Decrypted Message: %d\n", decryptedMessage);

    return 0;
}

