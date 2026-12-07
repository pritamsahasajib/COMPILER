#include <stdio.h>

int main()
{
    char ch, ch2;

    scanf("%c%c", &ch, &ch2);

    if (ch2 != '\n'){
        printf("Invalid.ASCII value is only for single digit");
        return 0;
    }

    printf("Character: %c\n", ch);
    printf("ASCII Value: %d\n", ch);

    if(ch>='0' && ch <='9')
        printf("It is a Digit.");
    else if(ch>='A' && ch <='Z')
        printf("It is a Upper case");
    else if(ch>='a' && ch <='z')
        printf("It is a Lower case");
    else
        printf("It is a Special Character");

    return 0;
}
