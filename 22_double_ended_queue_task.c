#include <stdio.h>

#define MAX 5

// Double ended Queue using array


void EnQueueAtFront(int *, int *, int *, int);
void EnQueueAtRear(int *, int *, int *, int);
int DeQueueFromFront(int *, int *, int *);
int DeQueueFromRear(int *, int *, int *);

void Display(int *, const int, const int);
int IsQueueFull(int, int);
int IsQueueEmpty(int, int);


int main(void)
{
    int arrQueue[MAX];
    int iDelData;

    int iFront = 0;
    int iRear = -1;

    EnQueueAtFront(arrQueue, &iFront, &iRear, 10);
    EnQueueAtFront(arrQueue, &iFront, &iRear, 20);
    EnQueueAtRear(arrQueue, &iFront, &iRear, 30);
    EnQueueAtRear(arrQueue, &iFront, &iRear, 40);
    
    Display(arrQueue, iFront, iRear);

    iDelData = DeQueueFromFront(arrQueue, &iFront, &iRear);
    if (iDelData != -1)
        printf("\nDeleted data is %d", iDelData);

    iDelData = DeQueueFromRear(arrQueue, &iFront, &iRear);
    if (iDelData != -1)
        printf("\nDeleted data is %d", iDelData);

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

    printf("\nDouble Endded Queue : ");
    if (iRear < iFront)
    {
        for ( ; iCounter <= MAX - 1; iCounter++)
            printf("|%d| - ", pQueue[iCounter]);

        iCounter = 0;
    }
    
    for ( ; iCounter <= iRear; iCounter++)
        printf("|%d| - ", pQueue[iCounter]);
}

void EnQueueAtFront(int *pQueue, int *piFront, int *piRear, int iNo)
{
    if (IsQueueFull(*piFront, *piRear))
    {
        printf("\nQueue is full");
        return;
    }

    if ((*piFront) == MAX - 1)
    {
        *piFront = 0;
        *piRear = 0;
    }
    else
        --(*piFront);

    pQueue[(*piFront)] = iNo;

    if (*piRear == -1)
        *piRear = *piFront;
}

void EnQueueAtRear(int *pQueue, int *piFront, int *piRear, int iNo)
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

int DeQueueFromFront(int *pQueue, int *piFront, int *piRear)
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
        (*piFront)--;

    return iDelData;
}

int DeQueueFromRear(int *pQueue, int *piFront, int *piRear)
{
    int iDelData;

    if (IsQueueEmpty(*piFront, *piRear))
    {
        printf("\nQueue is empty");
        return -1;
    }
    
    iDelData = pQueue[*piRear];

    if (*piFront == *piRear)
    {
        *piFront = 0;
        *piRear = -1;
    }
    else if (*piRear == MAX - 1)
        (*piRear) = 0;
    else
        (*piRear)--;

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

