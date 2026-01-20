#include <stdio.h>
#define MAX 100


int main(void)
{
    int arr[MAX];
    int iCounter1;
    int iCounter2;
    int iNumber;
    int iValue;

    printf("\nHow many numbers you want to sort : ");
    scanf("%d", &iNumber);

    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
    {
        printf("\nEnter %d element : ", iCounter1 + 1);
        scanf("%d", &arr[iCounter1]);
    }

    for (iCounter1 = 1; iCounter1 < iNumber; iCounter1++)
    {
        iValue = arr[iCounter1];

        for (iCounter2 = iCounter1 - 1; iCounter2 >= 0 && iValue < arr[iCounter2]; iCounter2--)
            arr[iCounter2 + 1] = arr[iCounter2];

        arr[iCounter2 + 1] = iValue;
    }

    printf("\nSorted elements are : ");
    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
        printf("%d ", arr[iCounter1]);

    return 0;
}

