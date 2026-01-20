#include <stdio.h>
#include <malloc.h>

struct node
{
    struct node *pLChild;
    int iData;
    struct node *pRChild;
};

void PreOrder(struct node *);
void InOrder(struct node *);
void PostOrder(struct node *);
void LevelOrder(struct node *);

void DeleteAll(struct node **);

int CountNodesVersion1(struct node *);
int CountNodesVersion2(struct node *);
int CountLeafNodes(struct node *);
int CountNonLeafNodes(struct node *);

int LargestElement(struct node *);
int SmallestElement(struct node *);

int Height(struct node *);
struct node * SearchBSTRecursive(struct node *, int);
struct node * SearchBSTNonRecursive(struct node *, int);

void InsertBST(struct node **, int);
void DeleteBST(struct node **, int);

int main(void)
{
    struct node *pRoot = NULL;
    struct node *pTemp = NULL;

    InsertBST(&pRoot, 100);
    InsertBST(&pRoot, 150);
    InsertBST(&pRoot, 90);
    InsertBST(&pRoot, 120);
    InsertBST(&pRoot, 80);
    InsertBST(&pRoot, 50);
    InsertBST(&pRoot, 140);
    InsertBST(&pRoot, 160);

    PreOrder(pRoot);                // 100  90  80  50  150 120 140 160
    InOrder(pRoot);                 // 50   80  90  100 120 140 150 160
    PostOrder(pRoot);               // 50   80  90  140 120 160 150 100

    LevelOrder(pRoot);              // 100  90  150 80  120 160 50  100

    printf("\nNode count is %d", CountNodesVersion1(pRoot));
    printf("\nNode count is %d", CountNodesVersion2(pRoot));
    printf("\nLeaf Node count is %d", CountLeafNodes(pRoot));
    printf("\nNon Leaf Node count is %d", CountNonLeafNodes(pRoot));
    printf("\nHeight of tree is %d", Height(pRoot));
    printf("\nSmallest element is %d", SmallestElement(pRoot));
    printf("\nLargest element is %d", LargestElement(pRoot));

    pTemp = SearchBSTRecursive(pRoot, 120);
    if (pTemp != NULL)
        printf("\n%d data found", pTemp -> iData);

    pTemp = SearchBSTNonRecursive(pRoot, 120);
    if (pTemp != NULL)
        printf("\n%d data found", pTemp -> iData);
    
    // DeleteBST(&pRoot, 50);
    // LevelOrder(pRoot);

    DeleteBST(&pRoot, 100);
    // LevelOrder(pRoot);

    PreOrder(pRoot);

    if (pRoot != NULL)
    {
        DeleteAll(&pRoot);
        pRoot = NULL;
    }

    PreOrder(pRoot);
    
    return 0;
}


void InsertBST(struct node **ppRoot, int iNo)
{
    struct node *pPtr = NULL;
    struct node *pParent = NULL;
    struct node *pNewNode = NULL;

    pPtr = *ppRoot;
    while (pPtr != NULL)
    {
        pParent = pPtr;
        if (iNo < pParent -> iData)
            pPtr = pPtr -> pLChild;

        else if (iNo > pPtr -> iData)
            pPtr = pPtr -> pRChild;

        else
        {
            printf("\nDuplicate data");
            return;
        }
    }

    pNewNode = (struct node *) malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("\nMemory allocation FAILED");
        return;
    }

    pNewNode -> iData = iNo;
    pNewNode -> pLChild = NULL;
    pNewNode -> pRChild = NULL;

    if (NULL == pParent)
        *ppRoot = pNewNode;
    
    else if (iNo < pParent -> iData)
        pParent -> pLChild = pNewNode;

    else
        pParent -> pRChild = pNewNode;

}

void PreOrder(struct node *pRoot)
{
    if (NULL == pRoot)
        return;
    
    printf("%d ", pRoot -> iData);
    PreOrder(pRoot -> pLChild);
    PreOrder(pRoot -> pRChild);
}

void InOrder(struct node *pRoot)
{
    if (NULL == pRoot)
        return;

    InOrder(pRoot -> pLChild);
    printf("%d ", pRoot -> iData);
    InOrder(pRoot -> pRChild);
}

void PostOrder(struct node *pRoot)
{
    if (NULL == pRoot)
        return;

    PostOrder(pRoot -> pLChild);
    PostOrder(pRoot -> pRChild);
    printf("%d ", pRoot -> iData);
}

void Levelorder(struct node *pRoot)
{
    struct node *pPtr = NULL;
    EnQueue(pRoot);

    while(!QueueEmpty())
    {
        pPtr = DeQueue();

        printf("%d\n", pPtr->iData);
        EnQueue(pPtr->pLChild);
        EnQueue(pPtr->pRChild);
    }
}

int CountNodesVersion1(struct node *pRoot)
{
    static int iCount = 0;

    if (NULL == pRoot)
        return 0;

    iCount++;
    CountNodesVersion1(pRoot -> pLChild);
    CountNodesVersion1(pRoot -> pRChild);

    return iCount;
}

int CountNodesVersion2(struct node *pRoot)
{
    if (NULL == pRoot)
        return 0;

    CountNodesVersion2(pRoot -> pLChild) + CountNodesVersion2(pRoot -> pRChild) + 1;
}

int CountLeafNodes(struct node *pRoot)
{
    static int iCount = 0;

    if (NULL == pRoot)
        return 0;

    if (pRoot -> pLChild == NULL && pRoot -> pRChild == NULL)
        iCount++;

    CountLeafNodes(pRoot -> pLChild);
    CountLeafNodes(pRoot -> pRChild);

    return iCount;
}

int CountNonLeafNodes(struct node *pRoot)
{
    static int iCount = 0;

    if (NULL == pRoot)
        return 0;

    if (pRoot -> pLChild != NULL || pRoot -> pRChild != NULL)
        iCount++;

    CountNonLeafNodes(pRoot -> pLChild);
    CountNonLeafNodes(pRoot -> pRChild);

    return iCount;
}

int Height(struct node *pRoot)
{
    if (NULL == pRoot)
        return 0;

    int iLeftHeight;
    int iRightHeight;

    iLeftHeight = Height(pRoot -> pLChild);
    iRightHeight = Height(pRoot -> pRChild);

    if (iLeftHeight > iRightHeight)
        return iLeftHeight + 1;

    else
        return iRightHeight + 1;
}

int SmallestElement(struct node *pRoot)
{
    if (NULL == pRoot)
        return 0;

    while (pRoot -> pLChild != NULL)
        pRoot = pRoot -> pLChild;

    return pRoot -> iData;
}

int LargestElement(struct node *pRoot)
{
    if (NULL == pRoot)
        return 0;

    while (pRoot -> pRChild != NULL)
        pRoot = pRoot -> pRChild;

    return pRoot -> iData;
}

struct node *SearchBSTRecursive(struct node *pRoot, int iKey)
{
    if (NULL == pRoot)
        return NULL;

    if (iKey < pRoot -> iData)
        return SearchBSTRecursive(pRoot -> pLChild, iKey);

    else if (iKey > pRoot -> iData)
        return SearchBSTRecursive(pRoot -> pRChild, iKey);
    
    else
        return pRoot;
}

struct node * SearchBSTNonRecursive(struct node *pRoot, int iKey)
{
    while (pRoot != NULL)
    {
        if (iKey < pRoot -> iData)
            pRoot = pRoot -> pLChild;

        else if (iKey > pRoot -> iData)
            pRoot = pRoot -> pRChild;
        
        else
            return pRoot;
    }

    return NULL;
}

void DeleteBST(struct node **ppRoot, int iKey)
{
    struct node *pPtr = NULL;
    struct node *pChild = NULL;
    struct node *pParent = NULL;
    struct node *pSuccessor = NULL;

    pPtr = *ppRoot;
    while (pPtr != NULL)
    {
        if (iKey == pPtr -> iData)
            break;

        pParent = pPtr;
        if (iKey < pPtr -> iData)
            pPtr = pPtr -> pLChild;
        else
            pPtr = pPtr -> pRChild;
    }

    if (NULL == pPtr)
    {
        printf("Data not found");
        return;
    }

    // pParent is NULL if data found at root

    if (pPtr -> pLChild != NULL && pPtr -> pRChild != NULL)
    {
        pSuccessor = pPtr -> pRChild;
        pParent = pPtr;

        while (pSuccessor != NULL)
        {
            pParent = pSuccessor;
            pSuccessor = pSuccessor -> pLChild;
        }

        pPtr -> iData = pSuccessor -> iData;
        pPtr = pSuccessor;
    }

    if (pPtr -> pLChild != NULL)
        pPtr = pPtr -> pLChild;
    else
        pPtr = pPtr -> pRChild;

    if (NULL == pParent)
        *ppRoot = pChild;
    else if (iKey < pParent -> iData)
        pParent -> pLChild = pChild;
    else
        pParent -> pRChild = pChild;

    free(pPtr);
}

void DeleteAll(struct node **ppRoot)
{
    if (NULL == *ppRoot)
        return;

    DeleteAll(&(*ppRoot) -> pLChild);
    DeleteAll(&(*ppRoot) -> pRChild);
    free(*ppRoot);
    *ppRoot = NULL;
}


