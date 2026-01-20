#include <stdio.h>
#define MAX 100


int main(void)
{
    int arr[MAX];
    int iCounter1;
    int iCounter2;
    int iNumber;
    int iTemp;
    int iMin;

    printf("\nHow many numbers you want to sort : ");
    scanf("%d", &iNumber);

    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
    {
        printf("\nEnter %d element : ", iCounter1 + 1);
        scanf("%d", &arr[iCounter1]);
    }

    for (iCounter1 = 0; iCounter1 < iNumber - 1; iCounter1++)
    {
        iMin = iCounter1;
        for (iCounter2 = iCounter1 + 1; iCounter2 < iNumber; iCounter2++)
        {
            if (arr[iMin] > arr[iCounter2])
                iMin = iCounter2;
        }

        if (iCounter1 != iMin)
        {
            arr[iCounter1] = arr[iCounter1] + arr[iMin];
            arr[iMin] = arr[iCounter1] - arr[iMin];
            arr[iCounter1] = arr[iCounter1] - arr[iMin];
        }
    }

    printf("\nSorted elements are : ");
    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
        printf("%d ", arr[iCounter1]);

    return 0;
}

