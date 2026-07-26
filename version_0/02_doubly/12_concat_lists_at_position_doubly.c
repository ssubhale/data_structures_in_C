#include <stdio.h>
#include <malloc.h>

// Concat lists at position in doubly linked lis

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
int CountNodes(struct node *);
void Display(struct node *);
void DeleteAll(struct node **);
void ConcatLists(struct node **, struct node **);
void ConcatAtPosition(struct node **, struct node **, int);

int main(void)
{
    struct node *pFirst = NULL;
    struct node *pSecond = NULL;

    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 10);

    InsertLast(&pSecond, 50);
    InsertLast(&pSecond, 60);
    InsertLast(&pSecond, 70);

    Display(pFirst);
    Display(pSecond);

    ConcatAtPosition(&pFirst, &pSecond, 2);

    Display(pFirst);

    if (pFirst != NULL)
    {
        DeleteAll(&pFirst);
        pFirst = NULL;
    }

    Display(pFirst);

    return 0;
}

int CountNodes(struct node *pHead)
{
    int iCount = 0;

    while (pHead != NULL)
    {
        iCount++;
        pHead = pHead -> pNext;
    }
    return iCount;
}

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    printf("\nList : ");
    while (pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    printf("NULL\n");
}

void InsertFirst(struct node **ppHead, int iNo)
{
    struct node *pNewNode = NULL;

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAILED");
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

void ConcatLists(struct node **ppHead1, struct node **ppHead2)
{
    struct node *pTemp = NULL;

    if (NULL == ppHead2)
        return;

    if (NULL == *ppHead1)
    {
        *ppHead1 = *ppHead2;
        *ppHead2 = NULL;
        return;
    }

    pTemp = *ppHead1;
    while (pTemp -> pNext != NULL)
        pTemp = pTemp -> pNext;

    pTemp -> pNext = *ppHead2;
    (*ppHead1) -> pPrev = pTemp;
    *ppHead2 = NULL;
}

void ConcatAtPosition(struct node **ppHead1, struct node **ppHead2, int iPosition)
{
    int iCount;
    struct node *pTemp1 = NULL;
    struct node *pTemp2 = NULL;

    iCount = CountNodes(*ppHead1);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Invalid position");
        return;
    }

    // We don't know 2nd list is present or not
    // We don't know 1st list is present or not
    // We surely know if 1st list is empty then position == 1

    if (NULL == *ppHead2)
        return;

    // Surely 2nd list is present
    // We don't know 1st list is present or not
    // We surely know if 1st list is empty then position == 1

    if (iPosition == 1)
    {
        ConcatLists(ppHead2, ppHead1);
        *ppHead1 = *ppHead2;
        *ppHead2 = NULL;
        return;
    }

    if (iPosition == iCount + 1)
    {
        ConcatLists(ppHead1, ppHead2);
        return;
    }
    
    pTemp1 = *ppHead1;
    iCount = 1;

    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp1 = pTemp1 -> pNext;
    }

    pTemp2 = *ppHead2;
    while (pTemp2 -> pNext != NULL)
        pTemp2 = pTemp2 -> pNext;

    pTemp2 -> pNext = pTemp1 -> pNext;
    pTemp1 -> pNext -> pPrev = pTemp2;

    pTemp1 -> pNext = *ppHead2;
    (*ppHead2) -> pPrev = pTemp1;
    *ppHead2 = NULL;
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

