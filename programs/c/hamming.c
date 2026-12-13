#include <stdio.h>

int main() {
    int h[8], r[8];   // positions 1 to 7

    // Sender side
    printf("Enter 4 data bits: ");
    scanf("%1d%1d%1d%1d", &h[3], &h[5], &h[6], &h[7]);

    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    printf("Hamming code: ");
    for (int i = 1; i <= 7; i++)
        printf("%d", h[i]);

    // Receiver side
    printf("\n\nEnter received code: ");
    for (int i = 1; i <= 7; i++)
        scanf("%1d", &r[i]);

    int c1 = r[1] ^ r[3] ^ r[5] ^ r[7];
    int c2 = r[2] ^ r[3] ^ r[6] ^ r[7];
    int c4 = r[4] ^ r[5] ^ r[6] ^ r[7];

    int pos = c4 * 4 + c2 * 2 + c1;

    if (pos == 0) {
        printf("No error (data is valid)\n");
    } else {
        printf("Error at position: %d\n", pos);
        r[pos] = !r[pos];   // flip the wrong bit

        printf("Corrected code: ");
        for (int i = 1; i <= 7; i++)
            printf("%d", r[i]);
        printf("\n");
    }

    return 0;
}
