
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char str[100];
char code[100];

// Convert input into numeric representation
void convert() {
    int i, j = 0;

    for (i = 0; str[i] != '\0'; i++) {

        // Ignore spaces
        if (isspace((unsigned char)str[i]))
            continue;

        // Digit (0-9) = 6
        // Multiple consecutive digits are treated as one number
        if (isdigit((unsigned char)str[i])) {

            if (i == 0 ||
                !isdigit((unsigned char)str[i - 1])) {
                code[j++] = '6';
            }
        }

        // Opening bracket = 4
        else if (str[i] == '(') {
            code[j++] = '4';
        }

        // Closing bracket = 5
        else if (str[i] == ')') {
            code[j++] = '5';
        }

        // Addition and subtraction = 2
        else if (str[i] == '+' || str[i] == '-') {
            code[j++] = '2';
        }

        // Multiplication and division = 3
        else if (str[i] == '*' || str[i] == '/') {
            code[j++] = '3';
        }

        // Alphabet (a-z) = 7
        else if (str[i] >= 'a' && str[i] <= 'z') {
            code[j++] = '7';
        }

        // Unknown character
        else {
            code[j++] = '?';
        }
    }

    code[j] = '\0';
}

// Perform one reduction at a time
int reduce() {
    int i;
    int len = strlen(code);

    for (i = 0; i < len; i++) {

        // V -> a | b | ... | z
        // Alphabet code 7 -> 6
        if (code[i] == '7') {
            code[i] = '6';
            return 1;
        }

        // E -> E+T | E-T
        // 626 -> 6
        if (i + 2 < len &&
            code[i] == '6' &&
            code[i + 1] == '2' &&
            code[i + 2] == '6') {

            code[i] = '6';

            memmove(&code[i + 1], &code[i + 3],
                    strlen(code) - i - 2);

            return 1;
        }

        // T -> T*F | T/F
        // 636 -> 6
        if (i + 2 < len &&
            code[i] == '6' &&
            code[i + 1] == '3' &&
            code[i + 2] == '6') {

            code[i] = '6';

            memmove(&code[i + 1], &code[i + 3],
                    strlen(code) - i - 2);

            return 1;
        }

        // F -> (E)
        // 465 -> 6
        if (i + 2 < len &&
            code[i] == '4' &&
            code[i + 1] == '6' &&
            code[i + 2] == '5') {

            code[i] = '6';

            memmove(&code[i + 1], &code[i + 3],
                    strlen(code) - i - 2);

            return 1;
        }
    }

    return 0;
}

// Main function
int main() {

    printf("Input the expression = ");
    fgets(str, sizeof(str), stdin);

    // Convert expression into numeric codes
    convert();

    // Print initial numeric representation
    printf("%s\n", code);

    // Check invalid characters
    if (strchr(code, '?') != NULL) {
        printf("It is not in the grammar\n");
        return 0;
    }

    // Perform reduction and print each step
    while (reduce()) {
        printf("%s\n", code);
    }

    // Final grammar checking
    if (strcmp(code, "6") == 0) {
        printf("It is in the grammar.\n");
    }
    else {
        printf("It is not in the grammar\n");
    }

    return 0;
}
