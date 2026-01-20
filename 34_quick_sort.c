#include <stdio.h>
#define MAX 100


int Partition(int [], int, int);
void Quick(int [], int, int);


int main(void)
{
    int arr[MAX];
    int iCounter;
    int iNumber;

    printf("\nHow many numbers you want to sort : ");
    scanf("%d", &iNumber);

    for (iCounter = 0; iCounter < iNumber; iCounter++)
    {
        printf("\nEnter %d element : ", iCounter + 1);
        scanf("%d", &arr[iCounter]);
    }

    Quick(arr, 0, iNumber - 1);

    printf("\nSorted elements are : ");
    for (iCounter = 0; iCounter < iNumber; iCounter++)
        printf("%d ", arr[iCounter]);

    return 0;
}

void Quick(int arr[], int iLow, int iUp)
{
    int iPivotloc;

    if (iLow >= iUp)
        return;

    iPivotloc = Partition(arr, iLow, iUp);
    Quick(arr, iLow, iPivotloc - 1);
    Quick(arr, iPivotloc + 1, iUp);
}


int Partition(int arr[], int iLow, int iUp)
{
    int iTemp;
    int iNo1 = iLow + 1;
    int iNo2 = iUp;
    int iPivot = arr[iLow];

    while (iNo1 < iNo2)
    {
        while ((arr[iNo1] < iPivot) && (iNo1 < iUp))
            iNo1++;

        while (arr[iNo2] > iPivot)
            iNo2--;

        if (iNo1 < iNo2)
        {
            arr[iNo1] = arr[iNo1] + arr[iNo2];
            arr[iNo2] = arr[iNo1] - arr[iNo2];
            arr[iNo1] = arr[iNo1] - arr[iNo2];
            iNo1++;
            iNo2--;
        }
        else
            iNo1++;
    }

    arr[iLow] = arr[iNo2];
    arr[iNo2] = iPivot;

    return iNo2;
}

