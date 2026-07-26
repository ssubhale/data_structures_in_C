#include <stdio.h>
#include <malloc.h>

// Delete last node from doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void Display(struct node *);
int DeleteLast(struct node **);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;
    int iDelData;

    InsertFirst(&pFirst, 10);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 50);

    Display(pFirst);

    iDelData = DeleteLast(&pFirst);
    printf("\nDeleted data : %d", iDelData);

    Display(pFirst);

    iDelData = DeleteLast(&pFirst);
    printf("\nDeleted data : %d", iDelData);

    Display(pFirst);

    iDelData = DeleteLast(&pFirst);
    printf("\nDeleted data : %d", iDelData);

    Display(pFirst);

    iDelData = DeleteLast(&pFirst);
    printf("\nDeleted data : %d", iDelData);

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

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("List is empty");
        return;
    }

    printf("\nList : ");
    while(pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
}

int DeleteLast(struct node **ppHead)
{
    int iDeldata;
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
        while(pTemp -> pNext != NULL)
            pTemp = pTemp -> pNext;

        pTemp -> pPrev -> pNext = NULL;
    }

    iDeldata = pTemp -> iData;
    free(pTemp);

    return iDeldata;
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

