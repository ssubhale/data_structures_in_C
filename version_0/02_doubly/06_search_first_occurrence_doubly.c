#include <stdio.h>
#include <malloc.h>

// Search first occurence in doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void Display(struct node *);
int SearchFirstOccurence(struct node *, int);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;
    int iPosition;

    InsertFirst(&pFirst, 10);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 50);

    Display(pFirst);

    iPosition = SearchFirstOccurence(pFirst, 10);
    printf("Data found at position %d\n", iPosition);

    InsertFirst(&pFirst, 60);
    InsertFirst(&pFirst, 70);

    Display(pFirst);

    iPosition = SearchFirstOccurence(pFirst, 20);
    printf("Data found at position %d\n", iPosition);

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

    pNewNode -> pPrev = NULL;
    pNewNode -> iData = iNo;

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

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nList is empty");
        return;
    }

    while (pHead != NULL)
    {
        printf("|%d| -> ",pHead -> iData);
        pHead = pHead -> pNext;
    }
    printf("NULL\n");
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

