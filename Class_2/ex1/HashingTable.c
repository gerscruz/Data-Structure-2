#include <stdio.h>

#define SLOTS 10 // Definición de consante

int hashTable[SLOTS];

void init(){
    for(int i = 0; i < SLOTS; i++) //Inicializar la tabla hash
        hashTable[i] = -1;
}

int hash_function(int key){
    int slot = key % SLOTS; // change this line for another function
    return slot;
}

void insert(int key){ 
    int slot = hash_function(key); 
    hashTable[slot] = key;
}

int search(int key){
    int slot = hash_function(key);
    if(hashTable[slot] != -1){
        return slot;
    }else{
        return -1;
    }
}

void printTable(){
    for(int i = 0; i < SLOTS; i++){
        printf("[%d] -> %d", i, hashTable[i]);
    }
}

int main(){
    init();
    insert(234);
    insert(543);
    insert(1);
    printTable();
    int key = 2;
    printf("\n Search for %d is: %d", key, search(key));
    return 0;
}