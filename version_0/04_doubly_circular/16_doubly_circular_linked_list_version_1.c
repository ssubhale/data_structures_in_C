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

    struct node *pFirst2 = NULL;
    struct node *pLast2 = NULL;

    InsertFirst(&pFirst1, &pLast1, 30);
    InsertFirst(&pFirst1, &pLast1, 20);
    InsertFirst(&pFirst1, &pLast1, 10);

    Display(pFirst1, pLast1);

    InsertLast(&pFirst1, &pLast1, 40);
    InsertLast(&pFirst1, &pLast1, 50);
    InsertLast(&pFirst1, &pLast1, 60);

    Display(pFirst1, pLast1);

    InsertAtPosition(&pFirst1, &pLast1, 20, 4);

    Display(pFirst1, pLast1);

    iNumber = DeleteFirst(&pFirst1, &pLast1);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst1, pLast1);

    iNumber = DeleteLast(&pFirst1, &pLast1);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst1, pLast1);

    iNumber = DeleteAtPosition(&pFirst1, &pLast1, 3);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst1, pLast1);

    iNumber = SearchFirstOccurence(pFirst1, pLast1, 20);
    if (iNumber != -1)
        printf("\nFirst occurence of %d is %d position", 20, iNumber);

    iNumber = SearchLastOccurence(pFirst1, pLast1, 20);
    if (iNumber != -1)
        printf("\nLast occurence of %d is %d position", 20, iNumber);

    iNumber = SearchAllOccurences(pFirst1, pLast1, 20);
    if (iNumber != -1)
        printf("\n%d found %d times", 20, iNumber);

    Display(pFirst1, pLast1);

    iNumber = CountNodes(pFirst1, pLast1);
    printf("\nTotal node count is %d", iNumber);
    
    PhysicalReverse(&pFirst1, &pLast1);
    Display(pFirst1, pLast1);

    PhysicalReverse(&pFirst1, &pLast1);
    Display(pFirst1, pLast1);

    ReverseDisplay(pFirst1, pLast1);
    Display(pFirst1, pLast1);

    InsertLast(&pFirst2, &pLast2, 100);
    InsertLast(&pFirst2, &pLast2, 200);
    InsertLast(&pFirst2, &pLast2, 300);

    Display(pFirst1, pLast1);
    Display(pFirst2, pLast2);

    ConcatLists(&pFirst1, &pLast1, &pFirst2, &pLast2);

    Display(pFirst1, pLast1);
    Display(pFirst2, pLast2);

    InsertLast(&pFirst2, &pLast2, 400);
    InsertLast(&pFirst2, &pLast2, 500);
    InsertLast(&pFirst2, &pLast2, 600);
    Display(pFirst1, pLast1);
    Display(pFirst2, pLast2);

    ConcatAtPosition(&pFirst1, &pLast1, &pFirst2, &pLast2, 3);

    Display(pFirst1, pLast1);
    Display(pFirst2, pLast2);

    if (pFirst1 != NULL)
    {
        DeleteAll(&pFirst1, &pLast1);
        pFirst1 = NULL;
    }
    if (pFirst2 != NULL)
    {
        DeleteAll(&pFirst2, &pLast2);
        pFirst2 = NULL;
    }

    Display(pFirst1, pLast1);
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
        pNewNode -> pPrev = pNewNode;
        pNewNode -> pNext = pNewNode;
    }
    else
    {
        (*ppTail) -> pNext = pNewNode;
        pNewNode -> pNext = *ppHead;
        pNewNode -> pPrev = (*ppTail);
        (*ppTail) = pNewNode;
    }
}

void InsertAtPosition(struct node **ppHead, struct node **ppTail, int iNo, int iPosition)
{
    int iCount;
    struct node *pNewNode = NULL;
    struct node *pTemp = NULL;

    iCount = CountNodes(*ppHead, *ppTail);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("\nInvalid position");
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
    pTemp -> pNext -> pPrev = pNewNode;
    pTemp -> pNext = pNewNode;
    pNewNode -> pPrev = pTemp;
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
        printf("Invalid position");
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
    if (NULL == *ppHead)
        return; 

    struct node *pCurrent = *ppHead;
    struct node *pNext = NULL;
    struct node *pTemp = NULL;

    do
    {
        pNext = pCurrent->pNext;
        
        pCurrent->pNext = pCurrent->pPrev;
        pCurrent->pPrev = pNext;

        pCurrent = pNext;
    }
    while (pCurrent != *ppHead);

    pTemp = *ppHead;
    *ppHead = *ppTail;
    *ppTail = pTemp;

    (*ppHead) -> pPrev = *ppTail;
    (*ppTail) -> pNext = *ppHead;
}

void ReverseDisplay(struct node *pHead, struct node *pTail)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    printf("\nList : ");
    do
    {
        printf("|%d| <-> ", pTail -> iData);
        pTail = pTail -> pPrev;
    }
    while (pTail != pHead -> pPrev);

    printf("\n");
}

void ConcatLists(struct node **ppHead1, struct node **ppTail1, struct node **ppHead2, struct node **ppTail2) 
{
    if (*ppHead2 == NULL)
        return;

    if (*ppHead1 == NULL)
    {
        *ppHead1 = *ppHead2;
        *ppTail1 = *ppTail2;

        (*ppTail1) -> pNext = *ppHead1;
        (*ppHead1) -> pPrev = *ppTail1;

        *ppHead2 = NULL;
        *ppTail2 = NULL;
        return;
    }

    (*ppTail1) -> pNext = *ppHead2;
    (*ppHead2) -> pPrev = *ppTail1;

    (*ppTail2) -> pNext = *ppHead1;
    (*ppHead1) -> pPrev = *ppTail2;

    *ppTail1 = *ppTail2;

    *ppHead2 = NULL;
    *ppTail2 = NULL;
}

void ConcatAtPosition(struct node **ppHead1, struct node **ppTail1, struct node **ppHead2, struct node **ppTail2, int iPosition)
{
    int iCount;
    struct node *pTemp1 = NULL;
    struct node *pTemp2 = NULL;

    iCount = CountNodes(*ppHead1, *ppTail1);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Invalid position\n");
        return;
    }

    if (NULL == *ppHead2)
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
    
    pTemp1 = *ppHead1;
    while (iCount < iPosition - 1)
    {
        iCount++;
        pTemp1 = pTemp1 -> pNext;
    }

    pTemp2 = *ppTail2;

    pTemp2 -> pNext = pTemp1 -> pNext;
    pTemp1 -> pNext -> pPrev = pTemp2;

    pTemp1 -> pNext = *ppHead2;
    (*ppHead2) -> pPrev = pTemp1;

    *ppHead2 = NULL;
    *ppTail2 = NULL;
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

