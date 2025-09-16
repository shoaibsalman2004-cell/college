#include <stdio.h>
#include <string.h>

int check(char table[5][5], char k) {
    int i, j;
    for (i = 0; i < 5; ++i)
        for (j = 0; j < 5; ++j) {
            if (table[i][j] == k)
                return 0;
        }
    return 1;
}

int main() {
    int i, j, key_len;
    char table[5][5];

    for (i = 0; i < 5; ++i)
        for (j = 0; j < 5; ++j)
            table[i][j] = '0';

    printf("**********Playfair Cipher************\n\n");

    printf("Enter the length of the Key: ");
    scanf("%d", &key_len);

    char key[key_len + 1];
    printf("Enter the Key: ");
    scanf("%s", key);

    for (i = 0; i < key_len; ++i) {
        if (key[i] == 'j')
            key[i] = 'i';
    }

    int flag;
    int count = 0;

    // Inserting the key into the table
    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            flag = 0;
            while (flag != 1) {
                if (count >= key_len)
                    goto l1;

                flag = check(table, key[count]);
                if (flag)
                    table[i][j] = key[count];
                ++count;
            }
        }
    }

l1:
    printf("\n");

    int val = 97;
    // Inserting other alphabets
    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            if (table[i][j] == '0') {
                flag = 0;
                while (flag != 1) {
                    if (val == 'j')
                        ++val;
                    flag = check(table, (char)val);
                    if (flag)
                        table[i][j] = (char)val;
                    ++val;
                }
            }
        }
    }

    printf("The table is as follows:\n");
    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }

    int l;
    printf("\nEnter the length of plain text (without spaces): ");
    scanf("%d", &l);

    printf("\nEnter the Plain text: ");
    char p[l + 1];
    scanf("%s", p);

    for (i = 0; i < l; ++i) {
        if (p[i] == 'j')
            p[i] = 'i';
    }

    printf("\nThe replaced text (j with i): ");
    for (i = 0; i < l; ++i)
        printf("%c ", p[i]);
    printf("\n");

    count = 0;
    for (i = 0; i < l; ++i) {
        if (p[i] == p[i + 1])
            count++;
    }

    printf("\nThe cipher has to enter %d bogus characters. It is either 'x' or 'z'.\n", count);

    int length = (l + count) % 2 == 0 ? (l + count) : (l + count + 1);

    printf("\nValue of length is %d.\n", length);
    char p1[length + 1];
    int k = 0;

    for (i = 0; i < l; ++i) {
        p1[k++] = p[i];
        if (p[i] == p[i + 1]) {
            p1[k++] = (p[i] == 'x') ? 'z' : 'x';
        }
    }

    if (k < length) {
        p1[k++] = 'x';
    }
    p1[k] = '\0';

    printf("The final text is: ");
    for (i = 0; i < length; ++i)
        printf("%c ", p1[i]);
    printf("\n");

    char cipher_text[length + 1];
    int r1, r2, c1, c2;

    for (k = 0; k < length; k += 2) {
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 5; ++j) {
                if (table[i][j] == p1[k]) {
                    r1 = i;
                    c1 = j;
                }
                if (table[i][j] == p1[k + 1]) {
                    r2 = i;
                    c2 = j;
                }
            }
        }

        if (r1 == r2) {
            cipher_text[k] = table[r1][(c1 + 1) % 5];
            cipher_text[k + 1] = table[r1][(c2 + 1) % 5];
        } else if (c1 == c2) {
            cipher_text[k] = table[(r1 + 1) % 5][c1];
            cipher_text[k + 1] = table[(r2 + 1) % 5][c1];
        } else {
            cipher_text[k] = table[r1][c2];
            cipher_text[k + 1] = table[r2][c1];
        }
    }
    cipher_text[length] = '\0';

    printf("\n\nThe Cipher text is:\n ");
    for (i = 0; i < length; ++i)
        printf("%c ", cipher_text[i]);
    printf("\n");

    return 0;
}

