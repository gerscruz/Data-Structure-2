#include <stdio.h>

int sequencialSearch(int data[], int size, int target){
    for(int i = 0; i <= size ; i++)
        if (data[i] == target)
            return i;

    return -1; // Not found
}

int main(){
    int data[] = {1, 4, 7, 2, 3, 9, 8};
    int size = 6;
    int target = 3;

    printf("El resultado es: %d \n", sequencialSearch(data, size, target));
    return 0;
}

