#include <stdio.h>
#include <malloc.h>

// Count node in doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void Display(struct node *);
int CountNodes(struct node *);
int DeleteFirst(struct node **);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;
    int iNodes = 0;
    int iDelData;

    InsertFirst(&pFirst, 10);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 50);

    Display(pFirst);

    iNodes = CountNodes(pFirst);
    printf("%d node in linked list\n", iNodes);

    iDelData = DeleteFirst(&pFirst);
    printf("%d data deleted\n",iDelData);

    Display(pFirst);

    iNodes = CountNodes(pFirst);
    printf("%d node in linked list\n", iNodes);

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
    int iCounter = 0;

    while (pHead != NULL)
    {
        iCounter++;
        pHead = pHead -> pNext;
    }

    return iCounter;
}

int DeleteFirst(struct node **ppHead)
{
    int iDelData;

    if (NULL == *ppHead)
    {
        printf("List is empty");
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

