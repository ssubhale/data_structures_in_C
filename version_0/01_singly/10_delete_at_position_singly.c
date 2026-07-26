#include <stdio.h>
#include <malloc.h>

// delete at position in singly linked list

struct node
{
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
void InsertAtPosition(struct node **, int, int);
void Display(struct node *);
int CountNodes(struct node *);
int DeleteAtPosition(struct node **, int);
int DeleteFirst(struct node **);
int DeleteLast(struct node **);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;

    Display(pFirst);

    InsertFirst(&pFirst, 50);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 30);
    InsertLast(&pFirst, 10);
    InsertLast(&pFirst, 20);
    InsertLast(&pFirst, 30);

    Display(pFirst);

    if (pFirst != NULL)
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
        printf("Memory allocation FAILED");
        return;
    }

    pNewNode -> iData = iNo;

    if (NULL == *ppHead)
    {
        pNewNode -> pNext = NULL;
        *ppHead = pNewNode;
        return;
    }

    pNewNode -> pNext = *ppHead;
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
        *ppHead = pNewNode;
        return;
    }

    pTemp = *ppHead;
    while (pTemp -> pNext != NULL)
        pTemp = pTemp -> pNext;

    pTemp -> pNext = pNewNode;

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

int CountNodes(struct node *pHead)
{
    int iCount = 0;

    while (pHead -> pNext != NULL)
    {
        iCount++;
        pHead = pHead -> pNext;
    }

    return iCount;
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

    pNewNode -> iData = iNo;
    iCount = 1;
    pTemp = *ppHead;

    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp = pTemp -> pNext;
    }

    pNewNode -> pNext = pTemp -> pNext;
    pTemp -> pNext = pNewNode;
}

int DeleteAtPosition(struct node **ppHead, int iPosition)
{
    int iCount;
    struct node *pTemp1 = NULL;
    struct node *pTemp2 = NULL;

    iCount = CountNodes(*ppHead);

    if (iPosition <= 0 || iPosition > iCount)
    {
        printf("Invalid position");
        return;
    }

    if (1 == iPosition)
        return DeleteFirst(ppHead);

    if (iPosition == iCount)
        return DeleteLast(ppHead);

    iCount = 1;
    pTemp1 = *ppHead;

    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp1 = pTemp1 -> pNext;
    }

    pTemp2 = pTemp1 -> pNext;       // Pointing to deleting node
    pTemp1 -> pNext = pTemp2 -> pNext;
    iCount = pTemp2 -> iData;
    free(pTemp2);
    pTemp2 = NULL;

    return iCount;
}

int DeleteFirst(struct node **ppHead)
{
    int iDelData;
    struct node *pTemp = NULL;

    if (NULL == *ppHead)
    {
        printf("List is empty");
        return -1;
    }

    pTemp = *ppHead;
    *ppHead = pTemp -> pNext;
    iDelData = pTemp -> iData;

    pTemp -> pNext = NULL;
    free(pTemp);
    pTemp = NULL;

    return iDelData;
}

int DeleteLast(struct node **ppHead)
{
    int iDelData = 0;
    struct node *pTemp = NULL;

    if (NULL == *ppHead)
    {
        printf("List is empty");
        return -1;
    }

    pTemp = *ppHead;
    if (NULL == pTemp -> pNext)
    {
        iDelData = pTemp -> iData;
        free(pTemp);
        *ppHead = NULL;
    }
    else
    {
        while (pTemp -> pNext -> pNext != NULL)
            pTemp = pTemp -> pNext;

        iDelData = pTemp -> iData;
        free(pTemp -> pNext);
        pTemp -> pNext = NULL;
    }

    return iDelData;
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

