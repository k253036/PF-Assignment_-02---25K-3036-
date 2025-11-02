#include <stdio.h>

// Function declarations //
void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);

int main() {
    char message[200];
    int choice;

    while (1) {
        printf("\n--- TCS Secure Message Utility ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to clear newline //

        switch (choice) {
            case 1: {
                printf("\nEnter message to encode: ");
                int i = 0;
                char ch;
                while ((ch = getchar()) != '\n' && i < 199) {
                    message[i] = ch;
                    i++;
                }
                message[i] = '\0';

                encodeMessage(message);

                printf("\nEncoded Message: ");
                int j = 0;
                while (message[j] != '\0') {
                    putchar(message[j]);
                    j++;
                }
                printf("\n");
                break;
            }

            case 2: {
                printf("\nEnter message to decode: ");
                int i = 0;
                char ch;
                while ((ch = getchar()) != '\n' && i < 199) {
                    message[i] = ch;
                    i++;
                }
                message[i] = '\0';

                decodeMessage(message);

                printf("\nDecoded Message: ");
                int j = 0;
                while (message[j] != '\0') {
                    putchar(message[j]);
                    j++;
                }
                printf("\n");
                break;
            }

            case 3:
                printf("\nExiting... Goodbye!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}

// Reverse //
void reverseString(char str[]) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }

    for (int i = 0, j = len - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Encode message: reverse + bit toggle //
void encodeMessage(char message[]) {
    reverseString(message);

    int i = 0;
    while (message[i] != '\0') {
        unsigned char ch = message[i];
        ch ^= (1 << 1);  // toggle 2nd bit //
        ch ^= (1 << 4);  // toggle 5th bit //
        message[i] = ch;
        i++;
    }
}

// Decode message: untoggle + reverse //
void decodeMessage(char message[]) {
    int i = 0;
    while (message[i] != '\0') {
        unsigned char ch = message[i];
        ch ^= (1 << 1);
        ch ^= (1 << 4);
        message[i] = ch;
        i++;
    }

    reverseString(message);
}
