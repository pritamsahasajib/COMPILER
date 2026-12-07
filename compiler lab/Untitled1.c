#include <stdio.h>

int main() {
    char str[100], word[100];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    sscanf(str, "%s", word);

    printf("Using scanf: %s\n", word);
    printf("Using fgets: %s", str);

    return 0;
}
