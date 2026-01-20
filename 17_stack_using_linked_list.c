#include <stdio.h>
#include <malloc.h>

#define MAX 10

struct node 
{
    int iData;
    struct node *pNext;
};

void Push(struct node **, int);
int Pop(struct node **);
int IsStackFull(struct node *);
int IsStackEmpty(struct node *);
void Display(struct node *);
void DeleteAll(struct node **);
int CountNodes(struct node *);


int main(void)
{
    struct node *pStack = NULL;
    int iPoppedData;

    Push(&pStack, 10);
    Push(&pStack, 20);
    Push(&pStack, 30);

    Display(pStack);

    iPoppedData = Pop(&pStack);
    if (iPoppedData != -1)
        printf("\nPopped data is %d", iPoppedData);

    Display(pStack);

    if (pStack != NULL)
    {
        DeleteAll(&pStack);
        pStack = NULL;
    }

    return 0;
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

void Push(struct node **ppHead, int iNo)
{
    struct node *pNewNode = NULL;

    if (IsStackFull(*ppHead))
    {
        printf("Stack overflow");
        return;
    }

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

int Pop(struct node **ppHead)
{
    int iPoppedData;
    struct node *pTemp = NULL;

    if (IsStackEmpty(*ppHead))
    {
        printf("Stack is empty");
        return -1;
    }

    pTemp = *ppHead;
    *ppHead = pTemp -> pNext;
    iPoppedData = pTemp -> iData;

    pTemp -> pNext = NULL;
    free(pTemp);

    return iPoppedData;
}


int IsStackFull(struct node *pHead)
{
    if (CountNodes(pHead) == MAX)
        return 1;
    return 0;
}

int IsStackEmpty(struct node *pHead)
{
    if (NULL == pHead)
        return 1;
    return 0;
}

void Display(struct node *pHead)
{
    if (NULL == pHead)
    {
        printf("\nStack is empty");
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

void DeleteAll(struct node **ppHead)
{
    struct node *pTemp = NULL;

    while (*ppHead != NULL)
    {
        pTemp = *ppHead;
        (*ppHead) = (*ppHead) -> pNext;
        free(pTemp);
        pTemp = NULL;
    }
}


