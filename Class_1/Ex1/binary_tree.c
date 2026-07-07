#include <stdio.h>

int binarySearch(int sortedData[], int size, int target){
    int lower = 0;
    int upper = size-1;

    while (lower <= upper){
        int middle = (int)((lower + upper)/2);
            
        if(sortedData[middle] == target){
            return middle;
        }

        if(target < sortedData[middle]){
            upper = middle - 1;

        }else{
            lower = middle + 1;
        }
    }

    return -1;
}

int main(){
    int data1[] = {1, 2, 3, 4, 5, 6, 7};
    int size1 = 7;
    int target1 = 1;

    int data2[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int size2 = 8;
    int target2 = 8;

    printf("El resultado 1 es: %d \n", binarySearch(data1, size1, target1));
    printf("El resultado 2 es: %d \n", binarySearch(data2, size2, target2));
    return 0;
}

