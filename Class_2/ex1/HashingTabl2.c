#include <stdio.h>

#define SLOTS 10 // Definición de consante

int hashTable[SLOTS][5];

//Tarea, una lista enlazada 

void init(){
    for(int i = 0; i < SLOTS; i++) {
        for(int j = 0; j < 5; j++){
            hashTable[i][j] = -1;
        }
    }
}

int hash_function(int key){
    int slot = key % SLOTS; // change this line for another function
    return slot;
}

void insert(int key){ 
    int slot = hash_function(key); 
    for (int i = 0; i < 5; i++)
    {
        if (hashTable[slot][i] == -1)
        {
            hashTable[slot][i] = key;
            break;
        }
        
    }
    
}

int search(int key){
    int slot = hash_function(key);
    for (int i = 0; i < 5; i++)
    {
        if(hashTable[slot][i] == -1){
            return -1;
        }else{
            if (hashTable[slot][i] == key)
            {
                return slot;
            }
            
        }
    }
    
}

void printTable(){
    for(int i = 0; i < SLOTS; i++){
        printf("SLOT [%d] :", i);
        for (int j = 0; j < 5; j++)
        {
            printf(" %d", hashTable[i][j]);
        }
        puts("\n");
    }
}

int main(){
    init();
    insert(234);
    insert(543);
    insert(123);
    printTable();
    int key = 2;
    printf("\n Search for %d is: %d", key, search(key));
    return 0;
}