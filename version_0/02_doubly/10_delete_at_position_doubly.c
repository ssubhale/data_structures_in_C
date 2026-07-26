#include <stdio.h>
#include <malloc.h>

// delete at position in doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
void InsertAtPosition(struct node **, int, int);
int CountNodes(struct node *);
int DeleteFirst(struct node**);
int DeleteLast(struct node**);
int DeleteAtPosition(struct node** , int);
void Display(struct node *);
void DeleteAll(struct node **);

int main(void)
{
    int iDelData;
    struct node *pFirst = NULL;

    Display(pFirst);

    InsertAtPosition(&pFirst, 10, 1);
    InsertAtPosition(&pFirst, 20, 2);
    InsertAtPosition(&pFirst, 30, 3);
    
    Display(pFirst);
    
    iDelData = DeleteAtPosition(&pFirst, 2);
    printf("\n%d data deleted", iDelData);
    
    Display(pFirst);

    InsertAtPosition(&pFirst, 40, 4);
    InsertAtPosition(&pFirst, 50, 5);
    InsertAtPosition(&pFirst, 60, 1);

    Display(pFirst);
    
    iDelData = DeleteAtPosition(&pFirst, 5);
    printf("\n%d data deleted", iDelData);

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

    while (pHead -> pNext != NULL)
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
    while(pTemp -> pNext != NULL)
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

int DeleteAtPosition(struct node **ppHead, int iPosition)
{
    int iCount;
    struct node *pTemp = NULL;

    iCount = CountNodes(*ppHead);

    if (iPosition <= 0 || iPosition > iCount)
    {
        printf("Invalid position");
        return -1;
    }

    if (1 == iPosition)
        return DeleteFirst(ppHead);

    if (iPosition == iCount)
        return DeleteLast(ppHead);

    iCount = 1;
    pTemp = *ppHead;
    while (iCount < iPosition)
    {
        iCount++;
        pTemp = pTemp -> pNext;
    }
    
    pTemp -> pPrev -> pNext = pTemp -> pNext;
    pTemp -> pNext -> pPrev = pTemp -> pPrev;
    iCount = pTemp -> iData;
    free(pTemp);
    pTemp = NULL;

    return iCount;
}

int DeleteFirst(struct node **ppHead)
{
    int iDelData;

    if (NULL == *ppHead)
    {
        printf("\nList is empty");
        return -1;
    }

    iDelData = (*ppHead) -> iData;

    if (NULL == (*ppHead) -> pNext)
    {
        free(*ppHead);
        *ppHead = NULL;
    }
    else
    {
        *ppHead = (*ppHead) -> pNext;
        free((*ppHead) -> pPrev);
        (*ppHead) -> pPrev = NULL;
    }

    return iDelData;
}

int DeleteLast(struct node **ppHead)
{
    int iDelData;
    struct node *pTemp = NULL;

    if (NULL == *ppHead)
    {
        printf("List is empty");
        return -1;
    }

    pTemp = *ppHead;

    if (pTemp -> pNext == NULL)
        *ppHead = NULL;

    else
    {
        while (pTemp -> pNext != NULL)
            pTemp = pTemp -> pNext;

        pTemp -> pPrev -> pNext = NULL;
    }

    iDelData = pTemp -> iData;
    free(pTemp);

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

