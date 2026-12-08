#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// STRUCTURE Employee
struct Employee {
    int key;
    char name[100];
    int age;
    bool isEmpty; // Helper flag to check if slot is EMPTY
};

// Global variables
struct Employee* HT;
int m;

// FUNCTION HASH(key)
int HASH(int key) {
    return key % m;
}

// FUNCTION INSERT(key, name, age)
void INSERT(int key, char* name, int age) {
    int address = HASH(key);
    int i = 0;

    while (i < m) {
        if (HT[address].isEmpty) {
            HT[address].key = key;
            strcpy(HT[address].name, name);
            HT[address].age = age;
            HT[address].isEmpty = false;
            printf("Record inserted at address %d\n", address);
            return;
        }
        address = (address + 1) % m;
        i = i + 1;
    }
    printf("Hash Table is Full\n");
}

// FUNCTION SEARCH(key)
void SEARCH(int key) {
    int address = HASH(key);
    int i = 0;

    while (i < m) {
        if (HT[address].isEmpty) {
            printf("Record not found\n");
            return;
        }
        if (HT[address].key == key) {
            printf("Record found at address %d\n", address);
            printf("%s %d\n", HT[address].name, HT[address].age);
            return;
        }
        address = (address + 1) % m;
        i = i + 1;
    }
    printf("Record not found\n");
}

// FUNCTION DISPLAY()
void DISPLAY() {
    for (int i = 0; i < m; i++) {
        if (HT[i].isEmpty) {
            printf("%d EMPTY\n", i);
        } else {
            printf("%d %d %s %d\n", i, HT[i].key, HT[i].name, HT[i].age);
        }
    }
}

// MAIN()
int main() {
    int N, key, age;
    char name[100];

    // READ m
    printf("Enter Hash Table size (m): ");
    if (scanf("%d", &m) != 1) return 1;

    // Dynamically allocate Hash Table based on size m
    HT = (struct Employee*)malloc(m * sizeof(struct Employee));

    // INITIALIZE all locations of HT as EMPTY
    for (int i = 0; i < m; i++) {
        HT[i].isEmpty = true;
    }

    // READ N
    printf("Enter number of records to insert (N): ");
    if (scanf("%d", &N) != 1) return 1;

    // FOR i = 1 TO N DO
    for (int i = 0; i < N; i++) {
        printf("Enter key, name, and age: ");
        scanf("%d %s %d", &key, name, &age);
        INSERT(key, name, age);
    }

    // DISPLAY()
    printf("\n--- Hash Table Display ---\n");
    DISPLAY();

    // READ key to be searched
    printf("\nEnter key to search: ");
    scanf("%d", &key);

    // SEARCH(key)
    SEARCH(key);

    // Free allocated memory
    free(HT);
    return 0;
}

