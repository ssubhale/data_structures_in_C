#include <stdio.h>
#define MAX 100

void Copy(int [], int [], int, int);
void Merge(int [], int [], int, int, int, int);
void MergeSort(int [], int, int);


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

    MergeSort(arr, 0, iNumber - 1);

    printf("\nSorted elements are : ");
    for (iCounter = 0; iCounter < iNumber; iCounter++)
        printf("%d ", arr[iCounter]);

    return 0;
}

void MergeSort(int arr[], int iLow, int iUp)
{
    int iMid;
    int temp[MAX];

    if (iLow < iUp)
    {
        iMid = (iLow + iUp) / 2;
        MergeSort(arr, iLow, iMid);
        MergeSort(arr, iMid + 1, iUp);

        Merge(arr, temp, iLow, iMid, iMid + 1, iUp);
        Copy(arr, temp, iLow, iUp);
    }
}

void Merge(int arr[], int temp[], int iLow1, int iUp1, int iLow2, int iUp2)
{
    int iNo1 = iLow1;
    int iNo2 = iLow2;
    int iNo3 = iLow1;

    while ((iNo1 <= iUp1) && (iNo2 <= iUp2))
    {
        if (arr[iNo1] <= arr[iNo2])
            temp[iNo3++] = arr[iNo1++];
        else
            temp[iNo3++] = arr[iNo2++];
    }

    while (iNo1 <= iUp1)
        temp[iNo3++] = arr[iNo1++];

    while (iNo2 <= iUp2)
        temp[iNo3++] = arr[iNo2++];
}

void Copy(int arr[], int temp[], int iLow, int iUp)
{
    int iCounter;

    for (iCounter = iLow; iCounter <= iUp; iCounter++)
        arr[iCounter] = temp[iCounter];
}


