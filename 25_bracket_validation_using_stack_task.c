#include <stdio.h>

#define STACK_SIZE 100
char chStack[STACK_SIZE];
int iTop = 1;


void Push(char);
char Pop(void);
int IsMatched(char, char);
int CheckBrackets(const char *);


int main(void)
{
    char arr[100];

    printf("Enter any string (with or without expression): ");
    gets(arr);

    if (CheckBrackets(arr))
        printf("Brackets are balanced\n");
    else
        printf("Brackets are NOT balanced\n");

    return 0;
}

void Push(char chChar)
{
    if (iTop < STACK_SIZE - 1)
        chStack[++iTop] = chChar;
}

char Pop(void)
{
    if (iTop >= 0)
        return chStack[iTop--];
    return '\0';
}

int IsMatched(char chOpen, char chClose)
{
    return (chOpen == '(' && chClose == ')') ||
           (chOpen == '{' && chClose == '}') ||
           (chOpen == '[' && chClose == ']');
}

int CheckBrackets(const char *pPtr) {
    iTop = -1;
    int iCounter;

    for (iCounter = 0; pPtr[iCounter] != '\0'; iCounter++)
    {
        char chChar = pPtr[iCounter];

        if (chChar == '(' || chChar == '{' || chChar == '[')
            Push(chChar);

        else if (chChar == ')' || chChar == '}' || chChar == ']')
        {
            if (iTop == -1)
                return 0;

            char chOpen = Pop();

            if (!IsMatched(chOpen, chChar)) return 0;
        }
    }
    return iTop == -1;
}

