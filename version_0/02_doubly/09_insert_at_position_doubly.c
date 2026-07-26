#include <stdio.h>
#include <malloc.h>

// Insert at position in singly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
int CountNodes(struct node*);
void InsertAtPosition(struct node **, int, int);
void Display(struct node *);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;

    InsertAtPosition(&pFirst, 10, 1);
    InsertAtPosition(&pFirst, 20, 2);
    InsertAtPosition(&pFirst, 30, 1);
    InsertAtPosition(&pFirst, 40, 4);
    InsertAtPosition(&pFirst, 50, 2);
    InsertAtPosition(&pFirst, 60, 6);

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
        printf("Memory allocation Failed");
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

void InsertAtPosition(struct node **ppHead, int iNo, int iPosition)
{
    int iCount;
    struct node *pNewNode = NULL;
    struct node *pTemp = NULL;

    iCount = CountNodes(*ppHead);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Invalid position");
        return;
    }

    if (1 == iPosition)
    {
        InsertFirst(ppHead, iNo);
        return;
    }

    if (iPosition == iCount + 1)
    {
        InsertLast(ppHead, iNo);
        return;
    }

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAILED");
        return;
    }

    iCount = 1;
    pNewNode -> iData = iNo;
    pTemp = *ppHead;

    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp = pTemp -> pNext;
    }

    pNewNode -> pNext = pTemp -> pNext;
    pNewNode -> pPrev = pTemp;
    pTemp -> pNext -> pPrev = pNewNode;
    pTemp -> pNext = pNewNode;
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

