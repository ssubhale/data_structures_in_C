#include <stdio.h>

#define MAX 5

void Push(int *, int *, int);
int Pop(int *, int *);
int IsStackFull(int);
int IsStackEmpty(int);
void Display(const int *, int);


int main(void)
{
    int iTop = -1;
    int iPoppeddata;
    int arrStack[MAX];

    Push(arrStack, &iTop, 10);
    Push(arrStack, &iTop, 20);
    Push(arrStack, &iTop, 30);

    Display(arrStack, iTop);

    iPoppeddata = Pop(arrStack, &iTop);
    if (iPoppeddata != -1)
        printf("\nPopped data is %d", iPoppeddata);

    Display(arrStack, iTop);

    return 0;
}

void Display(const int *pStack, int iTop)
{
    int iCounter;
    if (iTop == -1)
    {
        printf("\nStack is empty");
        return;
    }

    printf("\nStack : ");
    for (iCounter = 0; iCounter <= iTop; iCounter++)
        printf("|%d| - ", pStack[iCounter]);

    
}

void Push(int *pStack, int *piTop, int iNo)
{
    if (IsStackFull(*piTop))
    {
        printf("\nStack overflow");
        return;
    }
    pStack[++(*piTop)] = iNo;
}

int Pop(int * pStack, int *piTop)
{
    if (IsStackEmpty(*piTop))
    {
        printf("Stack is empty");
        return -1;
    }

    return pStack[(*piTop)--];
}

int IsStackFull(int iTop)
{
    if (iTop == MAX - 1)
        return 1;
    return 0;
}

int IsStackEmpty(int iTop)
{
    if (iTop == -1)
        return 1;
    return 0;
}

