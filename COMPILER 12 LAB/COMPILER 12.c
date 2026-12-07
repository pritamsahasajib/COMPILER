#include <stdio.h>
#include <string.h>

#define MAX 30
#define LEN 100

char lhs[MAX][20], rhs[MAX][LEN];
char nt[MAX][20];
int n, ntCount = 0;

char first[MAX][128];
char follow[MAX][128];

// Add element to set
int add(char set[], char ch)
{
    if (!set[(int)ch])
    {
        set[(int)ch] = 1;
        return 1;
    }
    return 0;
}

// Find Non-terminal index
int findNT(char name[])
{
    for (int i = 0; i < ntCount; i++)
    {
        if (strcmp(nt[i], name) == 0)
            return i;
    }
    return -1;
}

// Add Non-terminal
void addNT(char name[])
{
    if (findNT(name) == -1 && ntCount < MAX)
        strcpy(nt[ntCount++], name);
}

// Read grammar symbol (supports prime)
int getSymbol(char s[], int pos, char symbol[])
{
    int i = 0;

    symbol[i++] = s[pos++];

    if (s[pos] == '\'')
        symbol[i++] = s[pos++];

    symbol[i] = '\0';

    return pos;
}

// Check Non-terminal
int isNonTerminal(char ch)
{
    return ch >= 'A' && ch <= 'Z';
}

// Find FIRST
void findFirst()
{
    int change;    // whether any new element is added
    do
    {
        change = 0;

        for (int i = 0; i < n; i++)
        {
            int id = findNT(lhs[i]);

            if (strcmp(rhs[i], "#") == 0)
            {
                change |= add(first[id], '#');
                continue;
            }

            int pos = 0;
            int nullable = 1;    //PRODUCE EPSILON
            while (rhs[i][pos] && nullable)
            {
                char symbol[20];

                int next = getSymbol(rhs[i], pos, symbol);  //RHS

                int sid = findNT(symbol);

                if (sid != -1)   //NT
                {
                    for (int k = 0; k < 128; k++)
                    {
                        if (k != '#' && first[sid][k])  //SUB
                            change |= add(first[id], k);
                    }

                    nullable = first[sid]['#'];  //SUB # PARE KINA
                }
                else
                {
                    change |= add(first[id], symbol[0]);
                    nullable = 0;
                }

                pos = next;
            }

            if (nullable)
                change |= add(first[id], '#');     //ALL SUB # PARE
        }

    }
    while (change);
}

// Find FOLLOW
void findFollow()
{
    int change;

    add(follow[findNT(lhs[0])], '$');

    do
    {
        change = 0;

        for (int i = 0; i < n; i++)
        {
            int pos = 0;

            while (rhs[i][pos])
            {
                char symbol[20];
                int next = getSymbol(rhs[i], pos, symbol); //NT ANYWHERE

                int id = findNT(symbol);

                if (id != -1)    //NT
                {
                    int temp = next;
                    int nullable = 1;

                    while (rhs[i][temp] && nullable)
                    {
                        char nextSymbol[20];

                        int after = getSymbol(rhs[i], temp, nextSymbol);
                        int sid = findNT(nextSymbol);

                        if (sid != -1)
                        {
                            for (int k = 0; k < 128; k++)
                            {
                                if (k != '#' && first[sid][k])
                                    change |= add(follow[id], k);
                            }

                            nullable = first[sid]['#'];
                        }
                        else
                        {
                            change |= add(
                                          follow[id], nextSymbol[0]
                                      );
                            nullable = 0;
                        }

                        temp = after;
                    }

                    if (nullable)
                    {
                        int lhsID = findNT(lhs[i]);

                        for (int k = 0; k < 128; k++)
                        {
                            if (follow[lhsID][k])
                                change |= add(follow[id], k);
                        }
                    }
                }

                pos = next;
            }
        }

    }
    while (change);
}

// Print FIRST
void printFirst()
{
    printf("\nFIRST SETS:\n");

    for (int i = 0; i < ntCount; i++)
    {
        printf("FIRST(%s) = { ", nt[i]);

        for (int j = 0; j < 128; j++)
        {
            if (first[i][j])
                printf("%c ", j);
        }

        printf("}\n");
    }
}

// Print FOLLOW
void printFollow()
{
    printf("\nFOLLOW SETS:\n");

    for (int i = 0; i < ntCount; i++)
    {
        printf("FOLLOW(%s) = { ", nt[i]);

        for (int j = 0; j < 128; j++)
        {
            if (follow[i][j])
                printf("%c ", j);
        }

        printf("}\n");
    }
}

// Main Function
int main()
{
    char production[LEN];

    printf("Enter number of productions: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
        return 1;

    printf("Enter productions:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%99s", production);

        char *p = strchr(production, '=');

        if (p == NULL)
            return 1;

        int len = p - production;

        if (len >= 20)
            return 1;

        strncpy(lhs[i], production, len);
        lhs[i][len] = '\0';

        strcpy(rhs[i], p + 1);

        addNT(lhs[i]);
    }

    // Find Non-terminals from RHS
    for (int i = 0; i < n; i++)
    {
        int pos = 0;

        while (rhs[i][pos])
        {
            char symbol[20];

            int next = getSymbol(rhs[i], pos, symbol);

            if (isNonTerminal(symbol[0]))
                addNT(symbol);

            pos = next;
        }
    }

    findFirst();
    findFollow();

    printFirst();
    printFollow();

    return 0;
}

/*
S=aABd
A=Cc
A=#
C=bDh
C=#
B=eE
B=*
B=#
E=gFS



S=(L)
S=L'
L=aSL
L=#
L'=b
L'=L'L


S=AB
A=a
B=b
*/
