#include <stdio.h>
#include <malloc.h>

// Physical reverse of Doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
void Display(struct node *);
void PhysicalReverse(struct node **);
void ReverseDisplay(struct node *);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;

    InsertFirst(&pFirst, 50);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 10);

    InsertLast(&pFirst, 60);
    InsertLast(&pFirst, 70);
    InsertLast(&pFirst, 80);

    Display(pFirst);

    PhysicalReverse(&pFirst);

    Display(pFirst);

    ReverseDisplay(pFirst);

    if (NULL != pFirst)
    {
        DeleteAll(&pFirst);
        pFirst = NULL;
    }

    Display(pFirst);

    return 0;
}

void InsertFirst(struct node **ppHead, int iNo)
{
    struct node *pNewNode = NULL;

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allcoation FAILED");
        return;
    }

    pNewNode -> iData = iNo;
    pNewNode -> pPrev = NULL;

    if (NULL == *ppHead)
    {
        pNewNode -> pNext = NULL;
        *ppHead = pNewNode;
        return;
    }

    pNewNode -> pNext = *ppHead;
    (*ppHead) -> pPrev = pNewNode;
    *ppHead = pNewNode;
}

void InsertLast(struct node **ppHead, int iNo)
{
    struct node *pNewNode = NULL;
    struct node *pTemp = NULL;

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAILED");
        return;
    }

    pNewNode -> iData = iNo;
    pNewNode -> pNext = NULL;

    if (NULL == *ppHead)
    {
        pNewNode -> pPrev = NULL;
        *ppHead = pNewNode;
        return;
    }

    pTemp = *ppHead;
    while (pTemp -> pNext != NULL)
        pTemp = pTemp -> pNext;

    pTemp -> pNext = pNewNode;
    pNewNode -> pPrev = pTemp;
}

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    while (pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    printf("NULL\n");
}

void PhysicalReverse(struct node **ppHead)
{
    struct node *pCurrent = *ppHead;
    struct node *pNext = NULL;

    while (pCurrent != NULL)
    {
        pNext = pCurrent -> pNext;
        pCurrent -> pNext = pCurrent -> pPrev;
        pCurrent -> pPrev = pNext;

        *ppHead = pCurrent;
        pCurrent = pNext;
    }
}

void ReverseDisplay(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    while (pHead -> pNext != NULL)
        pHead = pHead -> pNext;

    while (pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pPrev;
    }
    printf("NULL\n");
}

void DeleteAll(struct node **ppHead)
{
    struct node *pTemp = NULL;

    while (*ppHead != NULL)
    {
        pTemp = *ppHead;
        (*ppHead) = (*ppHead) -> pNext;
        free(pTemp);
    }
}

