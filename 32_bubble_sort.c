#include <stdio.h>
#define MAX 100


int main(void)
{
    int arr[MAX];
    int iCounter1;
    int iCounter2;
    int iNumber;
    int iTemp;
    int iNoOfSwaps;


    printf("\nHow many numbers you want to sort : ");
    scanf("%d", &iNumber);

    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
    {
        printf("\nEnter %d element : ", iCounter1 + 1);
        scanf("%d", &arr[iCounter1]);
    }

    for (iCounter1 = 0; iCounter1 < iNumber - 1; iCounter1++)
    {
        iNoOfSwaps = 0;

        for (iCounter2 = 0; iCounter2 < iNumber - 1- iCounter1; iCounter2++)
        {
            if (arr[iCounter2] > arr[iCounter2 + 1])
            {
                arr[iCounter2] = arr[iCounter2] + arr[iCounter2 + 1];
                arr[iCounter2 + 1] = arr[iCounter2] - arr[iCounter2 + 1];
                arr[iCounter2] = arr[iCounter2] - arr[iCounter2 + 1];
                ++iNoOfSwaps;
            }
        }

        if (iNoOfSwaps == 0)
            break;
    }

    printf("\nSorted elements are : ");
    for (iCounter1 = 0; iCounter1 < iNumber; iCounter1++)
        printf("%d ", arr[iCounter1]);

    return 0;
}

