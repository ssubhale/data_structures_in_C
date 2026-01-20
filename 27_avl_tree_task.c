#include <stdio.h>
#include <malloc.h>

struct node
{
    int iData;
    struct node *pParent;
    struct node *pLChild;
    struct node *pRChild;
};

struct node *InsertBST(struct node **, int);
struct node *FindPivot(struct node *, int *, char *);

void PreOrder(struct node *);
void InOrder(struct node *);
void PostOrder(struct node *);

int Height(struct node *);

void RightRotation(struct node **);
void RightLeftRotation(struct node **);

void LeftRotation(struct node **);
void LeftRightRotation(struct node **);

int main(void)
{
    int iCounter;
    char chFlage = 'B';
    int iBalanceFactor = 0;
    struct node *pRoot = NULL;
    struct node *pPtr1 = NULL;
    struct node *pPtr2 = NULL;

    int iChoice;
    int iData;

    printf("\nDemonstration of Height Balance Tree (AVL Tree)");

    do
    {
        printf("\nPlease enter one option from below : \n\t1. Insert Node\n\t2. Preorder\n\t3. Inorder\n\t4. Postorder\n\t5. Exit\n\t : ");
        scanf("%d", &iChoice);

        if (iChoice <= 0 || iChoice > 6)
        {
            printf("Please enter valid choice !!\n");
            continue;
        }

        if (iChoice == 5)
        {
            printf("Exists successfully");
            return 0;
        }

        switch (iChoice)
        {
        case 1:
        {
            printf("\nEnter data : ");
            scanf("%d", &iData);
            pPtr1 = InsertBST(&pRoot, iData);

            pPtr2 = FindPivot(pPtr1, &iBalanceFactor, &chFlage);

            if (pPtr2 != NULL)
            {
                if (iBalanceFactor == 2)
                {
                    if (chFlage == 'R')
                    {
                        RightRotation(&pPtr2);
                    }
                    else
                        LeftRightRotation(&pPtr2);
                }
                else
                {
                    if (chFlage == 'L')
                    {
                        LeftRotation(&pPtr2);
                    }
                    else
                        RightLeftRotation(&pPtr2);
                }
            }
        }
        break;
        case 2:
            PreOrder(pRoot);
            break;
        case 3:
            InOrder(pRoot);
            break;
        case 4:
            PostOrder(pRoot);
            break;
        }
    } while (1);

    return 0;
}

struct node *InsertBST(struct node **ppRoot, int iNo)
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
            return NULL;
        }
    }

    pNewNode = (struct node *)malloc(sizeof(struct node));
    if (NULL == pNewNode)
    {
        printf("\nMemory allocation FAILED");
        return NULL;
    }

    pNewNode->iData = iNo;
    pNewNode -> pLChild = NULL;
    pNewNode -> pRChild = NULL;
    pNewNode -> pParent = NULL;

    if (NULL == pParent)
        *ppRoot = pNewNode;

    else if (iNo < pParent -> iData)
        pParent -> pLChild = pNewNode;

    else
        pParent -> pRChild = pNewNode;

    pNewNode -> pParent = pParent;

    return pNewNode;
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

struct node *FindPivot(struct node *pPtr, int *iBalanceFactor, char *chFlage)
{
    if (pPtr == NULL)
        return NULL;

    while (pPtr != NULL)
    {
        int iLeftHeight = Height(pPtr -> pLChild);
        int iRightHeight = Height(pPtr -> pRChild);

        *iBalanceFactor = iLeftHeight - iRightHeight;

        if (*iBalanceFactor == 2 || *iBalanceFactor == -2)
        {
            struct node *pChild = (*iBalanceFactor == 2) ? pPtr -> pLChild : pPtr -> pRChild;

            if (pChild != NULL)
            {
                if (*iBalanceFactor == 2)
                {
                    if (pChild -> pLChild != NULL)
                        *chFlage = 'L';
                    else if (pChild -> pRChild != NULL)
                        *chFlage = 'R';
                }
                else
                {
                    if (pChild -> pRChild != NULL)
                        *chFlage = 'L';
                    else if (pChild -> pLChild != NULL)
                        *chFlage = 'R';
                }
            }

            return pPtr;
        }

        pPtr = pPtr -> pParent;
    }

    return NULL;
}

void RightRotation(struct node **ppPivot)
{
    struct node *pTemp = (*ppPivot) -> pLChild;

    if (pTemp == NULL)
        return;

    (*ppPivot) -> pLChild = pTemp -> pRChild;

    if (pTemp -> pRChild != NULL)
        pTemp -> pRChild -> pParent = *ppPivot;

    pTemp -> pParent = (*ppPivot) -> pParent;

    if ((*ppPivot) -> pParent == NULL)
        *ppPivot = pTemp;
    else if ((*ppPivot) == (*ppPivot) -> pParent -> pLChild)
        (*ppPivot) -> pParent -> pLChild = pTemp;
    else
        (*ppPivot) -> pParent -> pRChild = pTemp;

    pTemp -> pRChild = *ppPivot;
    (*ppPivot) -> pParent = pTemp;
}

void LeftRotation(struct node **ppPivot)
{
    struct node *pTemp = (*ppPivot) -> pRChild;

    if (pTemp == NULL)
        return;

    (*ppPivot) -> pRChild = pTemp -> pLChild;

    if (pTemp -> pLChild != NULL)
        pTemp -> pLChild -> pParent = *ppPivot;

    pTemp -> pParent = (*ppPivot) -> pParent;

    if ((*ppPivot) -> pParent == NULL)
        *ppPivot = pTemp;
    else if ((*ppPivot) == (*ppPivot) -> pParent -> pLChild)
        (*ppPivot) -> pParent -> pLChild = pTemp;
    else
        (*ppPivot) -> pParent -> pRChild = pTemp;

    pTemp -> pLChild = *ppPivot;
    (*ppPivot) -> pParent = pTemp;
}

void LeftRightRotation(struct node **ppPivot)
{
    LeftRotation(&((*ppPivot) -> pLChild));
    RightRotation(ppPivot);
}

void RightLeftRotation(struct node **ppPivot)
{
    RightRotation(&((*ppPivot) -> pRChild));
    LeftRotation(ppPivot);
}
