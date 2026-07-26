#include <stdio.h>
#include <malloc.h>

// Singly circular linked list

struct node
{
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

    struct node *pFirst = NULL;
    struct node *pLast = NULL;

    struct node *pFirst2 = NULL;
    struct node *pLast2 = NULL;

    InsertFirst(&pFirst, &pLast, 30);
    InsertFirst(&pFirst, &pLast, 20);
    InsertFirst(&pFirst, &pLast, 10);

    Display(pFirst, pLast);

    InsertLast(&pFirst, &pLast, 40);
    InsertLast(&pFirst, &pLast, 50);
    InsertLast(&pFirst, &pLast, 60);

    Display(pFirst, pLast);

    InsertAtPosition(&pFirst, &pLast, 20, 4);

    Display(pFirst, pLast);

    iNumber = DeleteFirst(&pFirst, &pLast);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst, pLast);

    iNumber = DeleteLast(&pFirst, &pLast);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst, pLast);

    iNumber = DeleteAtPosition(&pFirst, &pLast, 3);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst, pLast);

    iNumber = SearchFirstOccurence(pFirst, pLast, 20);
    if (iNumber != -1)
        printf("\nFirst occurence of %d is %d position", 20, iNumber);

    iNumber = SearchLastOccurence(pFirst, pLast, 20);
    if (iNumber != -1)
        printf("\nLast occurence of %d is %d position", 20, iNumber);

    iNumber = SearchAllOccurences(pFirst, pLast, 20);
    if (iNumber != -1)
        printf("\n%d found %d times", 20, iNumber);

    Display(pFirst, pLast);

    iNumber = CountNodes(pFirst, pLast);
    printf("\nTotal node count is %d", iNumber);

    PhysicalReverse(&pFirst, &pLast);
    Display(pFirst, pLast);

    PhysicalReverse(&pFirst, &pLast);
    Display(pFirst, pLast);

    ReverseDisplay(pFirst, pLast);
    Display(pFirst, pLast);

    InsertLast(&pFirst2, &pLast2, 100);
    InsertLast(&pFirst2, &pLast2, 200);
    InsertLast(&pFirst2, &pLast2, 300);

    Display(pFirst, pLast);
    Display(pFirst2, pLast2);

    ConcatLists(&pFirst, &pLast, &pFirst2, &pLast2);
    Display(pFirst, pLast);
    Display(pFirst2, pLast2);

    InsertLast(&pFirst2, &pLast2, 400);
    InsertLast(&pFirst2, &pLast2, 500);
    InsertLast(&pFirst2, &pLast2, 600);
    Display(pFirst, pLast);
    Display(pFirst2, pLast2);

    ConcatAtPosition(&pFirst, &pLast, &pFirst2, &pLast2, 3);

    Display(pFirst, pLast);
    Display(pFirst2, pLast2);

    if (pFirst != NULL)
    {
        DeleteAll(&pFirst, &pLast);
        pFirst = NULL;
    }

    if (pFirst2 != NULL)
    {
        DeleteAll(&pFirst2, &pLast2);
        pFirst2 = NULL;
    }

    Display(pFirst, pLast);
    Display(pFirst2, pLast2);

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
        printf("List is empty");
        return;
    }

    printf("List :  -> ");
    do
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    while (pHead != pTail -> pNext);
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

    if (NULL == *ppHead)
    {
        *ppHead = pNewNode;
        *ppTail = pNewNode;
        (*ppTail) -> pNext = *ppHead;
        return;
    }

    pNewNode -> pNext = *ppHead;
    *ppHead = pNewNode;
    (*ppTail) -> pNext = *ppHead;
}

void InsertLast(struct node **ppHead, struct node **ppTail, int iNo)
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
        *ppHead = pNewNode;
        *ppTail = pNewNode;
        pNewNode -> pNext = *ppHead;
        return;
    }

    (*ppTail) -> pNext = pNewNode;
    (*ppTail) = pNewNode;
    pNewNode -> pNext = *ppHead;
}

void InsertAtPosition(struct node **ppHead, struct node **ppTail, int iNo, int iPosition)
{
    int iCount;
    struct node *pNewNode = NULL;
    struct node *pTemp = NULL;

    iCount = CountNodes(*ppHead, *ppTail);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Position Invalid");
        return;
    }

    if (iPosition == 1)
    {
        InsertFirst(ppHead, ppTail, iNo);
        return;
    }

    if (iPosition == iCount + 1)
    {
        InsertLast(ppHead, ppTail, iNo);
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
    pTemp -> pNext = pNewNode;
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
        *ppHead = (*ppHead) -> pNext;
        free((*ppTail) -> pNext);
        (*ppTail) -> pNext = *ppHead;
    }

    return iDelData;
}

int DeleteLast(struct node **ppHead, struct node **ppTail)
{
    int iDelData;

    struct node *pTemp = NULL;

    if (NULL == *ppTail)
        return -1;

    iDelData = (*ppTail) -> iData;

    if (*ppHead == *ppTail)
    {
        free(*ppTail);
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
        printf("Position Invalid");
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
        pTemp1 = pTemp1 -> pNext;
    }

    pTemp2 = pTemp1 -> pNext;
    pTemp1 -> pNext = pTemp2 -> pNext;
    iCount = pTemp2 -> iData;
    free(pTemp2);
    pTemp2 = NULL;

    return iCount;
}

int SearchFirstOccurence(struct node *pHead, struct node *pTail, int iKey)
{
    int iPosition = 1;

    do
    {
        if (pHead -> iData == iKey)
            return iPosition;

        pHead = pHead -> pNext;
        iPosition++;
    }
    while (pHead != pTail -> pNext);

    return 0;
}

int SearchLastOccurence(struct node *pHead, struct node *pTail, int iKey)
{
    int iCounter = 0;
    int iPosition = 0;

    do
    {   
        iCounter++;
        if (pHead -> iData == iKey)
            iPosition = iCounter;

        pHead = pHead -> pNext;
    }
    while (pHead != pTail -> pNext);

    return iPosition;
}

int SearchAllOccurences(struct node *pHead, struct node *pTail, int iKey)
{
    int iCount = 0;

    do
    {   
        if (pHead -> iData == iKey)
            iCount++;

        pHead = pHead -> pNext;
    }
    while (pHead != pTail -> pNext);

    return iCount;
}

void PhysicalReverse(struct node **ppHead, struct node **ppTail)
{
    struct node *pPrev = *ppTail;
    struct node *pCurrent = *ppHead;
    struct node *pNext = NULL;

    if (NULL == *ppHead)
        return;

    do
    {
        pNext = pCurrent -> pNext;
        pCurrent -> pNext = pPrev;
        pPrev = pCurrent;
        pCurrent = pNext;
    }
    while (pCurrent != *ppHead);

    *ppHead = pPrev;
    *ppTail = pCurrent;
}

void ReverseDisplay(struct node *pHead, struct node *pTail)
{
    if (NULL == pHead)
    {
        printf("List is empty");
        return;
    }

    PhysicalReverse(&pHead, &pTail);

    Display(pHead, pTail);

    PhysicalReverse(&pHead, &pTail);
}

void ConcatLists(struct node **ppHead1, struct node **ppTail1, struct node **ppHead2, struct node **ppTail2)
{
    if (NULL == *ppHead2)
        return;

    if (NULL == *ppHead1)
    {
        *ppHead1 = *ppHead2;
        *ppTail1 = *ppTail2;

        *ppHead2 = NULL;
        *ppTail2 = NULL;

        return;
    }

    (*ppTail1) -> pNext = *ppHead2;
    (*ppTail2) -> pNext = *ppHead1;
    *ppTail1 = *ppTail2;

    *ppHead2 = NULL;
    *ppTail2 = NULL;
}

void ConcatAtPosition(struct node **ppHead1, struct node **ppTail1, struct node **ppHead2, struct node **ppTail2, int iPosition)
{
    int iCount;
    struct node *pTemp = NULL, *pNext = NULL;

    iCount = CountNodes(*ppHead1, *ppTail1);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Invalid position\n");
        return;
    }

    if (*ppHead2 == NULL)
        return;

    if (iPosition == 1)
    {
        ConcatLists(ppHead2, ppTail2, ppHead1, ppTail1);
        *ppHead1 = *ppHead2;
        *ppTail1 = *ppTail2;

        *ppHead2 = NULL;
        *ppTail2 = NULL;

        return;
    }

    if (iPosition == iCount + 1)
    {
        ConcatLists(ppHead1, ppTail1, ppHead2, ppTail2);
        return;
    }

    pTemp = *ppHead1;
    iCount = 1;
    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp = pTemp -> pNext;
    }

    pNext = pTemp -> pNext;

    pTemp -> pNext = *ppHead2;
    (*ppTail2) -> pNext = pNext;

    *ppHead2 = NULL;
    *ppTail2 = NULL;
}

void DeleteAll(struct node **ppHead, struct node **ppTail)
{
    struct node *pTamp = NULL;

    (*ppTail) -> pNext = NULL;

    while (*ppHead != NULL)
    {
        pTamp = *ppHead;
        *ppHead = (*ppHead) -> pNext;
        free(pTamp);
    }

    *ppTail = NULL;
}

