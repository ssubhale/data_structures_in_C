#include <stdio.h>
#include <malloc.h>

// Count nodes in singly linked list

struct node
{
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
    int iNodes;
    int iDelData;

    InsertFirst(&pFirst, 10);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 50);

    Display(pFirst);

    iDelData = DeleteFirst(&pFirst);
    printf("%d data deleted\n", iDelData);

    iNodes = CountNodes(pFirst);
    printf("%d nodes in linked list.", iNodes);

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

    if (*ppHead == NULL)
    {
        pNewNode -> pNext = NULL;
        *ppHead = pNewNode;
        return;
    }
    
    pNewNode -> pNext = *ppHead;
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

