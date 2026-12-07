#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    int count = 0;

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != '\n') {
            count++;
        }
    }

    printf("Length without strlen: %d\n", count);
    printf("Length using strlen: %d\n", strlen(str) - 1);

    return 0;
}
