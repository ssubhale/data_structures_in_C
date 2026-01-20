#include <stdio.h>

#define MAX 5

// Queue using array


void EnQueue(int *, int *, int);
int DeQueue(int *, int *, int *);
void Display(int *, const int, const int);
int IsQueueFull(int );
int IsQueueEmpty(int );


int main(void)
{
    int arrQueue[MAX];
    int iDelData;

    int iFront = 0;
    int iRear = -1;

    EnQueue(arrQueue, &iRear, 10);
    EnQueue(arrQueue, &iRear, 20);
    EnQueue(arrQueue, &iRear, 30);

    Display(arrQueue, iFront, iRear);

    iDelData = DeQueue(arrQueue, &iFront, &iRear);
    if (iDelData != -1)
        printf("\nDeleted data is %d", iDelData);

    Display(arrQueue, iFront, iRear);

    EnQueue(arrQueue, &iRear, 40);
    EnQueue(arrQueue, &iRear, 50);
    EnQueue(arrQueue, &iRear, 60);

    Display(arrQueue, iFront, iRear);

    return 0;
}

void Display(int *pQueue, const int iFront, const int iRear)
{
    int iCounter;

    if (iRear == -1)
    {
        printf("\nQueue is empty");
        return;
    }
    
    printf("\nQueue : ");
    for (iCounter = iFront; iCounter <= iRear; iCounter++)
        printf("|%d| - ", pQueue[iCounter]);
}

void EnQueue(int *pQueue, int *piRear, int iNo)
{
    if (IsQueueFull(*piRear))
    {
        printf("\nQueue is full");
        return;
    }
    pQueue[++(*piRear)] = iNo;
}

int DeQueue(int *pQueue, int *piFront, int *piRear)
{
    int iDelData;

    if (IsQueueEmpty(*piRear))
    {
        printf("\nQueue is empty");
        return -1;
    }
    
    iDelData = pQueue[*piFront];

    if (*piFront == *piRear)
    {
        *piFront = 0;
        *piRear = -1;
    }
    else
        (*piFront)++;

    return iDelData;
}

int IsQueueFull(int iRear)
{
    if (iRear == MAX - 1)
        return 1;
    return 0;
}

int IsQueueEmpty(int iRear)
{
    if (iRear == -1)
        return 1;
    return 0;
}

