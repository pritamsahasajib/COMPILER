#include <stdio.h>
#include <ctype.h>

int main()
{
    char ch;

    printf("Enter a character: ");
    scanf("%c", &ch);

    printf("Character: %c\n", ch);

    if (isalpha(ch))
        printf("It is a Letter.");
    else if (isdigit(ch))
        printf("It is a Digit.");
    else if (isspace(ch))
        printf("It is a Whitespace.");
    else
        printf("It is a Special Symbol.");

    return 0;
}


//@
