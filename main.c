#include <stdio.h>
#include <malloc.h>

int main(void)
{
    int *pPtr = NULL;
    int iCounter;

    pPtr = (int *) malloc(5 * sizeof(int));

    if (NULL == pPtr)
    {
        printf("Memory allocation FAILED");
        return -1;
    }

    for (iCounter = 0; iCounter < 5; iCounter++)
    {
        printf("Enter %d value of array : ", iCounter + 1);
        scanf("%d",&pPtr[iCounter]);
    }

    for (iCounter = 0; iCounter < 5; iCounter++)
        printf("%d ", pPtr[iCounter]);

    return 0;
}

