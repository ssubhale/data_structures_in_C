#include <stdio.h>
#include <malloc.h>


struct node
{
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void InsertLast(struct node **, int);
void InsertAtPosition(struct node **, int, int);

void Display(struct node *);

int DeleteFirst(struct node **);
int DeleteLast(struct node **);
int DeleteAtPosition(struct node **, int);

int SearchFirstOccurence(struct node *, int);
int SearchLastOccurence(struct node *, int);
int SearchAllOccurences(struct node *, int);

int CountNodes(struct node *);

void PhysicalReverse(struct node **);
void ReverseDisplay(struct node *);

void ConcatLists(struct node **, struct node **);
void ConcatAtPosition(struct node **, struct node **, int);

void DeleteAll(struct node **);

int main(void)
{
    int iNumber;

    struct node *pFirst = NULL;
    struct node *pSecond = NULL;

    Display(pFirst);

    InsertFirst(&pFirst, 50);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 10);

    Display(pFirst);

    InsertLast(&pFirst, 60);
    InsertLast(&pFirst, 70);
    InsertLast(&pFirst, 80);

    Display(pFirst);

    InsertAtPosition(&pFirst, 20, 4);

    Display(pFirst);

    iNumber = DeleteFirst(&pFirst);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    iNumber = DeleteLast(&pFirst);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);
    
    Display(pFirst);

    iNumber = DeleteAtPosition(&pFirst, 4);
    if (iNumber != -1)
        printf("\nDeleted data is %d", iNumber);

    Display(pFirst);

    iNumber = SearchFirstOccurence(pFirst, 20);
    if (iNumber != -1)
        printf("\nFirst occurence of %d is %d position", 20, iNumber);

    iNumber = SearchLastOccurence(pFirst, 20);
    if (iNumber != -1)
        printf("\nLast occurence of %d is %d position", 20, iNumber);

    iNumber = SearchAllOccurences(pFirst, 20);
    if (iNumber != -1)
        printf("\n%d found %d times", 20, iNumber);

    Display(pFirst);

    iNumber = CountNodes(pFirst);
    printf("\nTotal node count is %d", iNumber);

    PhysicalReverse(&pFirst);
    Display(pFirst);

    PhysicalReverse(&pFirst);
    Display(pFirst);

    ReverseDisplay(pFirst);
    Display(pFirst);

    InsertLast(&pSecond, 100);
    InsertLast(&pSecond, 200);
    InsertLast(&pSecond, 300);
    Display(pFirst);
    Display(pSecond);

    ConcatLists(&pFirst, &pSecond);
    Display(pFirst);
    Display(pSecond);

    InsertLast(&pSecond, 400);
    InsertLast(&pSecond, 500);
    InsertLast(&pSecond, 600);
    Display(pFirst);
    Display(pSecond);

    ConcatAtPosition(&pFirst, &pSecond, 3);
    Display(pFirst);
    Display(pSecond);

    if (pFirst != NULL)
    {
        DeleteAll(&pFirst);
        pFirst = NULL;
    }

    if (pSecond != NULL)
    {
        DeleteAll(&pSecond);
        pSecond = NULL;
    }

    Display(pFirst);
    Display(pSecond);

    return 0;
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

    while (pHead != NULL)
    {
        iCount++;
        pHead = pHead -> pNext;
    }

    return iCount;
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

    if (iPosition == 1)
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
    pTemp -> pNext = pNewNode;
}

int DeleteFirst(struct node **ppHead)
{
    int iDelData;
    struct node *pTemp = NULL;

    if (NULL == *ppHead)
    {
        printf("\nList is empty");
        return -1;
    }

    pTemp = *ppHead;
    *ppHead = pTemp -> pNext;
    iDelData = pTemp -> iData;

    pTemp -> pNext = NULL;
    free(pTemp);

    return iDelData;
}

int DeleteLast(struct node **ppHead)
{
    int iDelData;
    struct node *pTemp = NULL;

    if (NULL == *ppHead)
    {
        printf("\nList is empty");
        return -1;
    }

    pTemp = *ppHead;
    if (NULL == pTemp -> pNext)
    {
        iDelData = pTemp -> iData;
        free(*ppHead);
        *ppHead = NULL;
    }
    else
    {
        while (pTemp -> pNext -> pNext != NULL)
            pTemp = pTemp -> pNext;

        iDelData = pTemp -> pNext -> iData;
        free(pTemp -> pNext);
        pTemp -> pNext = NULL;
    }

    return iDelData;
}

int DeleteAtPosition(struct node **ppHead, int iPosition)
{
    int iCount;
    struct node *pTemp1 = NULL;
    struct node *pTemp2 = NULL;

    if (NULL == *ppHead)
    {
        printf("\nList is empty");
        return -1;
    }

    iCount = CountNodes(*ppHead);

    if (iPosition <= 0 || iPosition > iCount + 1)
    {
        printf("Invalid position");
        return -1;
    }

    if (iPosition == 1)
        return DeleteFirst(ppHead);

    if (iPosition == iCount + 1)
        return DeleteLast(ppHead);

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

int SearchFirstOccurence(struct node *pHead, int iKey)
{
    int iPosition = 1;

    while (pHead != NULL)
    {   
        if (pHead -> iData == iKey)
            return iPosition;

        pHead = pHead -> pNext;
        iPosition++;
    }

    return 0;
}

int SearchLastOccurence(struct node *pHead, int iKey)
{
    int iCount = 0;
    int iPosition = 0;

    while (pHead != NULL)
    {
        iCount++;
        if (pHead -> iData == iKey)
            iPosition = iCount;

        pHead = pHead -> pNext;
    }

    return iPosition;
}

int SearchAllOccurences(struct node *pHead, int iKey)
{
    int iCount = 0;

    while (pHead != NULL)
    {
        if (pHead -> iData == iKey)
            iCount++;
        pHead = pHead -> pNext;
    }

    return iCount;
}

void PhysicalReverse(struct node **ppHead)
{
    struct node *pPrev = NULL;
    struct node *pCurrent = *ppHead;
    struct node *pNext = NULL;

    while (pCurrent != NULL)
    {
        pNext = pCurrent -> pNext;
        pCurrent -> pNext = pPrev;
        pPrev = pCurrent;
        pCurrent = pNext;
    }

    *ppHead = pPrev;
}

void ReverseDisplay(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    PhysicalReverse(&pHead);
    Display(pHead);
    PhysicalReverse(&pHead);
}

void ConcatLists(struct node **ppHead1, struct node **ppHead2)
{
    struct node *pTemp = NULL;

    if (NULL == *ppHead2)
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
    
    if (NULL == *ppHead2)
        return;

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

    iCount = 1;
    pTemp1 = *ppHead1;

    while (iCount < iPosition - 1)
    {
        iCount++;    
        pTemp1 = pTemp1 -> pNext;
    }

    pTemp2 = *ppHead2;
    while (pTemp2 -> pNext != NULL)
        pTemp2 = pTemp2 -> pNext;

    pTemp2 -> pNext = pTemp1 -> pNext;
    pTemp1 -> pNext = *ppHead2;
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

