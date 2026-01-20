#include <stdio.h>
#include <malloc.h>

// Doubly circular linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, struct node **, int);
void InsertLast(struct node **, struct node **, int);
void InsertAtPosition(struct node **, struct node **, int, int);

void Display(struct node *, struct node *);

int DeleteFirst(struct node **, struct node **);
int DeleteLast(struct node **, struct node **);
int DeleteAtPosition(struct node **, struct node **, int);

int SearchFirstOccurence(struct node *, struct node *, int);
int SearchLastOccurence(struct node *, struct node *, int);
int SearchAllOccurences(struct node *, struct node *, int);

int CountNodes(struct node *, struct node *);

void PhysicalReverse(struct node **, struct node **);
void ReverseDisplay(struct node *, struct node *);

void ConcatLists(struct node **, struct node **, struct node **, struct node **);
void ConcatAtPosition(struct node **, struct node **, struct node **, struct node **, int);

void DeleteAll(struct node **, struct node **);


int main(void)
{
    int iNumber;

    struct node *pFirst1 = NULL;
    struct node *pLast1 = NULL;

    InsertFirst(&pFirst1, &pLast1, 70);
    InsertFirst(&pFirst1, &pLast1, 60);
    InsertFirst(&pFirst1, &pLast1, 50);
    InsertFirst(&pFirst1, &pLast1, 40);
    InsertFirst(&pFirst1, &pLast1, 30);
    InsertFirst(&pFirst1, &pLast1, 20);
    InsertFirst(&pFirst1, &pLast1, 10);

    Display(pFirst1, pLast1);


    iNumber = DeleteAtPosition(&pFirst1, &pLast1, 3);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst1, pLast1);


    if (pFirst1 != NULL)
    {
        DeleteAll(&pFirst1, &pLast1);
        pFirst1 = NULL;
    }
    
    Display(pFirst1, pLast1);
    

    return 0;
}

int CountNodes(struct node *pHead, struct node *pTail)
{
    int iCount = 0;
    if (NULL == pHead)
        return 0;

    do
    {
        iCount++;
        pHead = pHead -> pNext;
    } 
    while (pHead != pTail -> pNext);
    
    return iCount;
}

void Display(struct node *pHead, struct node *pTail)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    printf("\nList : ");
    do
    {
        printf("|%d| <-> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    while (pHead != pTail -> pNext);
    printf("\n");
}

void InsertFirst(struct node **ppHead, struct node **ppTail, int iNo)
{
    struct node *pNewNode = NULL;

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAILED");
        return;
    }

    pNewNode -> iData = iNo;

    if (*ppHead == NULL) 
    {
        *ppHead = pNewNode;
        *ppTail = pNewNode;
        pNewNode -> pNext = pNewNode;
        pNewNode -> pPrev = pNewNode;
    }
    else 
    {
        pNewNode -> pNext = *ppHead;
        pNewNode -> pPrev = *ppTail;
        (*ppHead) -> pPrev = pNewNode;
        (*ppTail) -> pNext = pNewNode;

        *ppHead = pNewNode;
    }
}


int DeleteFirst(struct node **ppHead, struct node **ppTail)
{
    int iDelData;

    if (NULL == *ppHead)
        return -1;

    iDelData = (*ppHead) -> iData;

    if (*ppHead == *ppTail)
    {
        free(*ppHead);
        *ppHead = NULL;
    }
    else
    {
        (*ppTail)->pNext = (*ppHead)->pNext;
        (*ppHead)->pNext->pPrev = *ppTail;
        free(*ppHead);
        *ppHead = (*ppTail)->pNext;
    }

    return iDelData;
}

int DeleteLast(struct node **ppHead, struct node **ppTail)
{
    int iDelData;

    struct node *pTemp = NULL;

    if (NULL == *ppHead)
        return -1;

    iDelData = (*ppTail) -> iData;

    if (*ppHead == *ppTail)
    {
        free(*ppHead);
        *ppHead = NULL;
        *ppTail = NULL;
    }
    else
    {
        pTemp = *ppHead;
        while (pTemp -> pNext != *ppTail)
            pTemp = pTemp -> pNext;

        free(*ppTail);
        *ppTail = pTemp;
        (*ppTail) -> pNext = *ppHead;
        (*ppHead) -> pPrev = *ppTail;
    }

    return iDelData;
}


int DeleteAtPosition(struct node **ppHead, struct node **ppTail, int iPosition)
{
    int iCount;
    struct node *pTemp1 = NULL;
    struct node *pTemp2 = NULL;

    iCount = CountNodes(*ppHead, *ppTail);

    if (iPosition <= 0 || iPosition > iCount)
    {
        printf("Invalid position\n");
        return -1;
    }

    if (iPosition == 1)
        return DeleteFirst(ppHead, ppTail);

    if (iPosition == iCount)
        return DeleteLast(ppHead, ppTail);

    iCount = 1;
    pTemp1 = *ppHead;

    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp1 = pTemp1->pNext;
    }

    pTemp2 = pTemp1->pNext;
    pTemp1->pNext = pTemp2->pNext;
    pTemp2->pNext->pPrev = pTemp1;

    iCount = pTemp2->iData;
    free(pTemp2);

    return iCount;
}









void DeleteAll(struct node **ppHead, struct node **ppTail)
{
    struct node *pTemp = NULL;

    (*ppHead) -> pPrev = NULL;
    (*ppTail) -> pNext = NULL;

    while (*ppHead != NULL)
    {
        pTemp = *ppHead;
        *ppHead = (*ppHead) -> pNext;
        free(pTemp);
    }

    *ppHead = NULL;
    *ppTail = NULL;
}

