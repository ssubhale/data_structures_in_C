#include <stdio.h>

#define MAX 5

// Queue using array 
// (Circular queue is implemented using array only because there no sence to implement circular queue using linked list)


void EnQueue(int *, int *, int *, int);
int DeQueue(int *, int *, int *);
void Display(int *, const int, const int);
int IsQueueFull(int, int);
int IsQueueEmpty(int, int);


int main(void)
{
    int arrQueue[MAX];
    int iDelData;

    int iFront = 0;
    int iRear = -1;

    EnQueue(arrQueue, &iFront, &iRear, 10);
    EnQueue(arrQueue, &iFront, &iRear, 20);
    EnQueue(arrQueue, &iFront, &iRear, 30);
    
    Display(arrQueue, iFront, iRear);

    iDelData = DeQueue(arrQueue, &iFront, &iRear);
    if (iDelData != -1)
        printf("\nDeleted data is %d", iDelData);

    Display(arrQueue, iFront, iRear);

    EnQueue(arrQueue, &iFront, &iRear, 40);
    EnQueue(arrQueue, &iFront, &iRear, 50);
    EnQueue(arrQueue, &iFront, &iRear, 60);

    Display(arrQueue, iFront, iRear);

    return 0;
}

void Display(int *pQueue, const int iFront, const int iRear)
{
    int iCounter = iFront;

    if (iRear == -1)
    {
        printf("\nQueue is empty");
        return;
    }

    printf("\nCircular Queue : ");
    if (iRear < iFront)
    {
        for ( ; iCounter <= MAX - 1; iCounter++)
            printf("|%d| - ", pQueue[iCounter]);

        iCounter = 0;
    }
    
    for ( ; iCounter <= iRear; iCounter++)
        printf("|%d| - ", pQueue[iCounter]);
}

void EnQueue(int *pQueue, int *piFront, int *piRear, int iNo)
{
    if (IsQueueFull(*piFront, *piRear))
    {
        printf("\nQueue is full");
        return;
    }

    if ((*piRear) == MAX - 1)
        *piRear = 0;

    else
        ++(*piRear);

    pQueue[(*piRear)] = iNo;
}

int DeQueue(int *pQueue, int *piFront, int *piRear)
{
    int iDelData;

    if (IsQueueEmpty(*piFront, *piRear))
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
    else if (*piFront == MAX - 1)
        (*piFront) = 0;
    else
        (*piFront)++;

    return iDelData;
}

int IsQueueFull(int iFront, int iRear)
{
    if ((iFront == 0 && iRear == MAX - 1) || (iRear == iFront - 1 && iRear != -1))
        return 1;
    return 0;
}

int IsQueueEmpty(int iFront, int iRear)
{
    if (iFront == 0 && iRear == -1)
        return 1;
    return 0;
}

