#include <stdio.h>
#define MAX 100

void Display(int [], int);
void Rearrange(int [], int, int);
int DeleteNode(int arr[], int *);
void BuildHeap(int [], int);
void HeapSort(int [], int);

int main(void)
{
    int arr[MAX];
    int iCounter;
    int iNumber;

    printf("\nHow many numbers you want to sort: ");
    scanf("%d", &iNumber);

    for (iCounter = 0; iCounter < iNumber; iCounter++)
    {
        printf("\nEnter %d element: ", iCounter + 1);
        scanf("%d", &arr[iCounter]);
    }

    printf("\nEntered list is: ");
    Display(arr, iNumber);

    HeapSort(arr, iNumber);

    printf("\nSorted list is: ");
    Display(arr, iNumber);

    return 0;
}

void HeapSort(int arr[], int iSize)
{
    int iMax;
    BuildHeap(arr, iSize);

    printf("\nHeap is: ");
    Display(arr, iSize);

    while (iSize > 1)
    {
        // Swap first element (largest) with the last element
        iMax = arr[0];
        arr[0] = arr[iSize - 1];
        arr[iSize - 1] = iMax;
        iSize--; // Reduce heap size
        Rearrange(arr, 0, iSize - 1);
    }
}

void BuildHeap(int arr[], int iSize)
{
    int i;
    for (i = (iSize / 2) - 1; i >= 0; i--)
    {
        Rearrange(arr, i, iSize - 1);
    }
}

void Rearrange(int arr[], int iNo, int iSize)
{
    int iLeft = 2 * iNo + 1;
    int iRight = iLeft + 1;
    int largest = iNo;
    int temp;

    if (iLeft <= iSize && arr[iLeft] > arr[largest])
        largest = iLeft;

    if (iRight <= iSize && arr[iRight] > arr[largest])
        largest = iRight;

    if (largest != iNo)
    {
        arr[iNo] = arr[iNo] + arr[largest];
        arr[largest] = arr[iNo] - arr[largest];
        arr[iNo] = arr[iNo] - arr[largest];
        
        Rearrange(arr, largest, iSize);
    }
}

void Display(int arr[], int iNo)
{
    int iCounter;
    for (iCounter = 0; iCounter < iNo; iCounter++)  // Fixed loop range
        printf("%d ", arr[iCounter]);
    printf("\n");
}

