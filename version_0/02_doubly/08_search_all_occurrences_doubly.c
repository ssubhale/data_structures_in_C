#include <stdio.h>
#include <malloc.h>

// Search all occurences in doubly linked list

struct node
{
    struct node *pPrev;
    int iData;
    struct node *pNext;
};

void InsertFirst(struct node **, int);
void Display(struct node *);
int SearchAllOccurences(struct node *, int);
void DeleteAll(struct node **);

int main(void)
{
    struct node *pFirst = NULL;
    int iCount;

    InsertFirst(&pFirst, 10);
    InsertFirst(&pFirst, 20);
    InsertFirst(&pFirst, 30);
    InsertFirst(&pFirst, 40);
    InsertFirst(&pFirst, 50);

    Display(pFirst);

    iCount = SearchAllOccurences(pFirst, 10);
    printf("%d matching data found in list\n", iCount);
    
    InsertFirst(&pFirst, 60);
    InsertFirst(&pFirst, 70);
    InsertFirst(&pFirst, 20);

    Display(pFirst);

    iCount = SearchAllOccurences(pFirst, 20);
    printf("%d matching data found in list\n", iCount);

    Display(pFirst);

    if (pFirst != NULL)
    {
        DeleteAll(&pFirst);
        pFirst = NULL;
    }

    Display(&pFirst);
    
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
        printf("Memory allocation FAILED");
        return;
    }

    while (pHead != NULL)
    {
        printf("|%d| -> ", pHead -> iData);
        pHead = pHead -> pNext;
    }
    printf("NULL\n");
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

