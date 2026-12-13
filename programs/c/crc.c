#include <stdio.h>
#include <string.h>

// Modulo-2 (XOR) division: stores the remainder in rem
void divide(char data[], char gen[], char rem[]) {
    char temp[200];
    strcpy(temp, data);

    int n = strlen(data);
    int g = strlen(gen);

    for (int i = 0; i <= n - g; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < g; j++) {
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    // Last g-1 bits are the remainder
    strcpy(rem, temp + n - g + 1);
}

int main() {
    char data[100], gen[30], padded[200], rem[30], codeword[200], received[200];

    printf("Enter data bits: ");
    scanf("%99s", data);
    printf("Enter generator bits: ");
    scanf("%29s", gen);

    int g = strlen(gen);

    // Sender side: append g-1 zeros and divide
    strcpy(padded, data);
    for (int i = 0; i < g - 1; i++) {
        strcat(padded, "0");
    }

    divide(padded, gen, rem);

    strcpy(codeword, data);
    strcat(codeword, rem);

    printf("CRC bits: %s\n", rem);
    printf("Transmitted codeword: %s\n", codeword);

    // Receiver side: divide received data by the generator
    printf("\nEnter received codeword: ");
    scanf("%199s", received);

    if (strlen(received) != strlen(codeword)) {
        printf("Data is INVALID (wrong length)\n");
        return 0;
    }

    divide(received, gen, rem);

    // All zeros in remainder means no error detected
    if (strchr(rem, '1') == NULL) {
        printf("Data is VALID (no error detected)\n");
    } else {
        printf("Data is INVALID (error detected)\n");
    }

    return 0;
}
