#include <stdio.h>
#include <malloc.h>

#define MAX 5

// Priority Queue using linked list

struct node
{
    int iData;
    int iPriority;
    struct node *pNext;
};

void InsertFirst(struct node **, int, int);
int CountNodes(struct node *);
int IsQueueFull(struct node *);
int IsQueueEmpty(struct node *);

void EnQueue(struct node **, int, int);
int DeQueue(struct node **);                // Always delete first
void Display(struct node *);
void DeleteAll(struct node **);


int main(void)
{
    int iDelData;
    struct node *pQueue = NULL;

    EnQueue(&pQueue, 10, 3);
    EnQueue(&pQueue, 20, 5);
    EnQueue(&pQueue, 30, 1);
    EnQueue(&pQueue, 40, 2);
    EnQueue(&pQueue, 50, 4);

    Display(pQueue);

    iDelData = DeQueue(&pQueue);
    if (iDelData != -1)
        printf("\nDeleted data is %d", iDelData);

    Display(pQueue);

    if (pQueue != NULL)
    {
        DeleteAll(&pQueue);
        pQueue = NULL;
    }

    Display(pQueue);

    return 0;
}

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nQueue is empty");
        return;
    }

    printf("\nPriority Queue : ");
    while (pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    printf("NULL\n");
}

void InsertFirst(struct node **ppHead, int iNo, int iPriority)
{
    struct node *pNewNode = NULL;

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAILED");
        return;
    }

    pNewNode -> iData = iNo;
    pNewNode -> iPriority = iPriority;

    if (NULL == *ppHead)
    {
        pNewNode -> pNext = NULL;
        *ppHead = pNewNode;
        return;
    }

    pNewNode -> pNext = *ppHead;
    *ppHead = pNewNode;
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

int IsQueueFull(struct node *pHead)
{
    int iCount;

    iCount = CountNodes(pHead);
    if (iCount == MAX)
        return 1;
    return 0;
}

int IsQueueEmpty(struct node *pHead)
{
    if (NULL == pHead)
        return 1;
    return 0;
}

void EnQueue(struct node **ppHead, int iNo, int iPriority)
{
    struct node *pNewNode = NULL;
    struct node *pTemp = NULL;

    if (IsQueueFull(*ppHead))
    {
        printf("\nQueue is full");
        return;
    }

    if (NULL == *ppHead || iPriority > (*ppHead) -> iPriority)
    {
        InsertFirst(ppHead, iNo, iPriority);
        return;
    }

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("Memory allocation FAIELD");
        return;
    }

    pNewNode -> iData = iNo;
    pNewNode -> iPriority = iPriority;

    pTemp = *ppHead;
    while (pTemp -> pNext != NULL)
    {
        if (iPriority > pTemp -> pNext -> iPriority)
        {
            pNewNode -> pNext = pTemp -> pNext;
            pTemp -> pNext = pNewNode;
            return;
        }
        pTemp = pTemp -> pNext;
    }

    pNewNode -> pNext = NULL;
    pTemp -> pNext = pNewNode;
}

int DeQueue(struct node **ppHead)
{
    int iDelData;
    struct node *pTemp = NULL;

    if (IsQueueEmpty(*ppHead))
    {
        printf("\nQueue is empty");
        return -1;
    }

    pTemp = *ppHead;
    *ppHead = pTemp -> pNext;
    iDelData = pTemp -> iData;

    pTemp -> pNext = NULL;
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

