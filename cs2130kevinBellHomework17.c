/*
 * Kevin Bell
 * Program - Relations: Properties and Closures
 * CS 2130
 * Dr. Mark Huson
 * File: cs2130kevinBellHomework17.c
 * This program performs various operations on relations represented 
 * as Boolean matrices.
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 20

// Function prototypes
void readRelation(int matrix[MAX_SIZE][MAX_SIZE], int *size); 
void printMatrix(int matrix[MAX_SIZE][MAX_SIZE], int size); 
void meet(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
          int C[MAX_SIZE][MAX_SIZE], int size);
void join(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
          int C[MAX_SIZE][MAX_SIZE], int size);
void booleanProduct(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
                    int C[MAX_SIZE][MAX_SIZE], int size);
void complement(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                int size);
void transpose(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
               int size);
bool isReflexive(int A[MAX_SIZE][MAX_SIZE], int size);
bool isSymmetric(int A[MAX_SIZE][MAX_SIZE], int size);
bool isAntisymmetric(int A[MAX_SIZE][MAX_SIZE], int size);
bool isTransitive(int A[MAX_SIZE][MAX_SIZE], int size);
void reflexiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                      int size);
void symmetricClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                      int size);
void transitiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                       int size);

int main() {
    int A[MAX_SIZE][MAX_SIZE] = {0}, B[MAX_SIZE][MAX_SIZE] = {0};
    int meetMatrix[MAX_SIZE][MAX_SIZE] = {0}, joinMatrix[MAX_SIZE][MAX_SIZE] = {0};
    int boolProductMatrix[MAX_SIZE][MAX_SIZE] = {0}, complementMatrix[MAX_SIZE][MAX_SIZE] = {0};
    int transposeMatrix[MAX_SIZE][MAX_SIZE] = {0}, closureMatrix[MAX_SIZE][MAX_SIZE] = {0};
    int sizeA = 0, sizeB = 0, maxSize = 0;

    printf("Enter the first relation (as ordered pairs, 0 0 to end):\n");
    readRelation(A, &sizeA);
    printf("Array A =\n");
    printMatrix(A, sizeA);

    printf("Enter the second relation (as ordered pairs, 0 0 to end):\n");
    readRelation(B, &sizeB);
    printf("Array B =\n");
    printMatrix(B, sizeB);

    maxSize = (sizeA > sizeB) ? sizeA : sizeB;

    meet(A, B, meetMatrix, maxSize);
    printf("The meet of A and B:\n");
    printMatrix(meetMatrix, maxSize);

    join(A, B, joinMatrix, maxSize);
    printf("The join of A and B:\n");
    printMatrix(joinMatrix, maxSize);

    booleanProduct(A, B, boolProductMatrix, maxSize);
    printf("The Boolean product of A and B:\n");
    printMatrix(boolProductMatrix, maxSize);

    complement(A, complementMatrix, sizeA);
    printf("The complement of A:\n");
    printMatrix(complementMatrix, sizeA);

    transpose(A, transposeMatrix, sizeA);
    printf("The transpose of A:\n");
    printMatrix(transposeMatrix, sizeA);

    printf("Relation A is %sreflexive\n", isReflexive(A, sizeA) ? "" : "NOT ");
    printf("Relation A is %ssymmetric\n", isSymmetric(A, sizeA) ? "" : "NOT ");
    printf("Relation A is %santisymmetric\n", 
           isAntisymmetric(A, sizeA) ? "" : "NOT ");
    printf("Relation A is %stransitive\n", isTransitive(A, sizeA) ? "" : "NOT ");

    reflexiveClosure(A, closureMatrix, sizeA);
    printf("The reflexive closure of A:\n");
    printMatrix(closureMatrix, sizeA);

    symmetricClosure(A, closureMatrix, sizeA);
    printf("The symmetric closure of A:\n");
    printMatrix(closureMatrix, sizeA);

    transitiveClosure(A, closureMatrix, sizeA);
    printf("The transitive closure of A:\n");
    printMatrix(closureMatrix, sizeA);

    return 0;
}

// Function definitions
void readRelation(int matrix[MAX_SIZE][MAX_SIZE], int *size) {
    // Reads a relation from the user as ordered pairs
    int x, y;
    *size = 0;
    while (true) {
        scanf("%d %d", &x, &y);
        if (x == 0 && y == 0) break;
        if (x > 0 && x <= MAX_SIZE && y > 0 && y <= MAX_SIZE) {
            matrix[x-1][y-1] = 1;
            if (*size < x) *size = x;
            if (*size < y) *size = y;
        } else {
            printf("Error: values must be between 1 and %d\n", MAX_SIZE);
        }
    }
}

void printMatrix(int matrix[MAX_SIZE][MAX_SIZE], int size) {
    // Prints a matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void meet(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
          int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the meet of two relations
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] & B[i][j];
        }
    }
}

void join(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
          int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the join of two relations
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] | B[i][j];
        }
    }
}

void booleanProduct(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], 
                    int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the Boolean product of two relations
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = 0;
            for (int k = 0; k < size; k++) {
                C[i][j] |= A[i][k] & B[k][j];
            }
        }
    }
}

void complement(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                int size) {
    // Computes the complement of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = !A[i][j];
        }
    }
}

void transpose(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
               int size) {
    // Computes the transpose of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[j][i] = A[i][j];
        }
    }
}

bool isReflexive(int A[MAX_SIZE][MAX_SIZE], int size) {
    // Checks if a relation is reflexive
    for (int i = 0; i < size; i++) {
        if (A[i][i] == 0) return false;
    }
    return true;
}

bool isSymmetric(int A[MAX_SIZE][MAX_SIZE], int size) {
    // Checks if a relation is symmetric
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (A[i][j] != A[j][i]) return false;
        }
    }
    return true;
}

bool isAntisymmetric(int A[MAX_SIZE][MAX_SIZE], int size) {
    // Checks if a relation is antisymmetric
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i != j && A[i][j] && A[j][i]) return false;
        }
    }
    return true;
}

bool isTransitive(int A[MAX_SIZE][MAX_SIZE], int size) {
    // Checks if a relation is transitive
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (A[i][j]) {
                for (int k = 0; k < size; k++) {
                    if (A[j][k] && !A[i][k]) return false;
                }
            }
        }
    }
    return true;
}

void reflexiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                      int size) {
    // Computes the reflexive closure of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    for (int i = 0; i < size; i++) {
        C[i][i] = 1;
    }
}

void symmetricClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                      int size) {
    // Computes the symmetric closure of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (C[i][j]) C[j][i] = 1;
        }
    }
}

void transitiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], 
                       int size) {
    // Computes the transitive closure of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    for (int k = 0; k < size; k++) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                C[i][j] |= (C[i][k] & C[k][j]);
            }
        }
    }
}
