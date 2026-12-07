
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char str[100];
int pos = 0;

// Function declarations
int E();
int T();
int F();
int N();
int V();
int D();

// E -> E+T | E-T | T
int E()
{

    // First check T
    if (!T())
        return 0;

    // Check addition and subtraction
    while (str[pos] == '+' || str[pos] == '-')
    {

        pos++;  // Move to next character

        if (!T())
            return 0;
    }

    return 1;
}

// T -> T*F | T/F | F
int T()
{

    // First check F
    if (!F())
        return 0;

    // Check multiplication and division
    while (str[pos] == '*' || str[pos] == '/')
    {

        pos++;  // Move to next character

        if (!F())
            return 0;
    }

    return 1;
}

// F -> (E) | N | V
int F()
{

    // Check opening bracket
    if (str[pos] == '(')
    {

        pos++;

        // Check expression inside bracket
        if (!E())
            return 0;

        // Check closing bracket
        if (str[pos] == ')')
        {
            pos++;
            return 1;
        }

        return 0;
    }

    // Check number or alphabet
    if (isdigit((unsigned char)str[pos]))
        return N();

    if (islower((unsigned char)str[pos]))
        return V();

    return 0;
}

// N -> DN | D
// Check one or more digits
int N()
{

    if (!D())
        return 0;

    while (D())
    {
        // Continue checking digits
    }

    return 1;
}

// V -> a | b | c | ... | z
// Check lowercase alphabet
int V()
{

    if (islower((unsigned char)str[pos]))
    {
        pos++;
        return 1;
    }

    return 0;
}

// D -> 0 | 1 | 2 | ... | 9
// Check digit
int D()
{

    if (isdigit((unsigned char)str[pos]))
    {
        pos++;
        return 1;
    }

    return 0;
}

// Main function
int main()
{

    printf("Enter an expression: ");
    scanf("%99s", str);

    pos = 0;

    // Check grammar and entire input
    if (E() && str[pos] == '\0')
    {
        printf("It is in the grammar.\n");
    }
    else
    {
        printf("It is not in the grammar.\n");
    }

    return 0;
}




/*
E → E+T | E-T | T
T → T*F | T/F | F
F → (E) | N | V
N → DN | D
V → a | b | c | ... | z
D → 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9

............
E  → TE'
E' → +TE' | -TE' | ε
T  → FT'
T' → *FT' | /FT' | ε
F  → (E) | N | V
N  → DN | D
V  → a | b | c | ... | z
D  → 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
.............

E() handles addition and subtraction.
T() handles multiplication, division and modulus.
P() handles power (^).
F() handles unary minus and brackets.
N() handles one or more digits.
D() checks a single digit.
V() checks a lowercase alphabet.
*/
