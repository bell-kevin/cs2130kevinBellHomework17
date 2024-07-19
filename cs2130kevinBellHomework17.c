/*
 * Kevin Bell
 * Program - Relations: Properties and Closures
 * CS 2130
 * Dr. Mark Huson
 * File: cs2130kevinBellHomework17.c
 * This program performs various operations on relations represented as Boolean matrices.
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 20

// Function prototypes
void readRelation(int matrix[MAX_SIZE][MAX_SIZE], int *size); // Reads a relation from the user
void printMatrix(int matrix[MAX_SIZE][MAX_SIZE], int size); // Prints a matrix
void meet(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the meet of two relations
void join(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the join of two relations
void booleanProduct(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the Boolean product of two relations
void complement(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the complement of a relation
void transpose(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the transpose of a relation
bool isReflexive(int A[MAX_SIZE][MAX_SIZE], int size); // Checks if a relation is reflexive
bool isSymmetric(int A[MAX_SIZE][MAX_SIZE], int size); // Checks if a relation is symmetric
bool isAntisymmetric(int A[MAX_SIZE][MAX_SIZE], int size); // Checks if a relation is antisymmetric
bool isTransitive(int A[MAX_SIZE][MAX_SIZE], int size); // Checks if a relation is transitive
void reflexiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the reflexive closure of a relation
void symmetricClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the symmetric closure of a relation
void transitiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size); // Computes the transitive closure of a relation

int main() {
    int A[MAX_SIZE][MAX_SIZE] = {0}, B[MAX_SIZE][MAX_SIZE] = {0}; // Initialize two relations A and B
    int meetMatrix[MAX_SIZE][MAX_SIZE] = {0}, joinMatrix[MAX_SIZE][MAX_SIZE] = {0}; // Initialize matrices for meet and join
    int boolProductMatrix[MAX_SIZE][MAX_SIZE] = {0}, complementMatrix[MAX_SIZE][MAX_SIZE] = {0}; // Initialize matrices for Boolean product and complement
    int transposeMatrix[MAX_SIZE][MAX_SIZE] = {0}, closureMatrix[MAX_SIZE][MAX_SIZE] = {0}; // Initialize matrices for transpose and closure
    int sizeA = 0, sizeB = 0, maxSize = 0; // Initialize sizes

    printf("Enter the first relation (as ordered pairs, 0 0 to end):\n");
    readRelation(A, &sizeA); // Read the first relation
    printf("Array A =\n");
    printMatrix(A, sizeA); // Print the first relation

    printf("Enter the second relation (as ordered pairs, 0 0 to end):\n");
    readRelation(B, &sizeB); // Read the second relation
    printf("Array B =\n");
    printMatrix(B, sizeB); // Print the second relation

    maxSize = (sizeA > sizeB) ? sizeA : sizeB; // Determine the maximum size

    meet(A, B, meetMatrix, maxSize); // Compute the meet of A and B
    printf("The meet of A and B:\n");
    printMatrix(meetMatrix, maxSize); // Print the meet

    join(A, B, joinMatrix, maxSize); // Compute the join of A and B
    printf("The join of A and B:\n");
    printMatrix(joinMatrix, maxSize); // Print the join

    booleanProduct(A, B, boolProductMatrix, maxSize); // Compute the Boolean product of A and B
    printf("The Boolean product of A and B:\n");
    printMatrix(boolProductMatrix, maxSize); // Print the Boolean product

    complement(A, complementMatrix, sizeA); // Compute the complement of A
    printf("The complement of A:\n");
    printMatrix(complementMatrix, sizeA); // Print the complement

    transpose(A, transposeMatrix, sizeA); // Compute the transpose of A
    printf("The transpose of A:\n");
    printMatrix(transposeMatrix, sizeA); // Print the transpose

    printf("Relation A is %sreflexive\n", isReflexive(A, sizeA) ? "" : "NOT "); // Check if A is reflexive
    printf("Relation A is %ssymmetric\n", isSymmetric(A, sizeA) ? "" : "NOT "); // Check if A is symmetric
    printf("Relation A is %santisymmetric\n", isAntisymmetric(A, sizeA) ? "" : "NOT "); // Check if A is antisymmetric
    printf("Relation A is %stransitive\n", isTransitive(A, sizeA) ? "" : "NOT "); // Check if A is transitive

    reflexiveClosure(A, closureMatrix, sizeA); // Compute the reflexive closure of A
    printf("The reflexive closure of A:\n");
    printMatrix(closureMatrix, sizeA); // Print the reflexive closure

    symmetricClosure(A, closureMatrix, sizeA); // Compute the symmetric closure of A
    printf("The symmetric closure of A:\n");
    printMatrix(closureMatrix, sizeA); // Print the symmetric closure

    transitiveClosure(A, closureMatrix, sizeA); // Compute the transitive closure of A
    printf("The transitive closure of A:\n");
    printMatrix(closureMatrix, sizeA); // Print the transitive closure

    return 0;
}

// Function definitions
void readRelation(int matrix[MAX_SIZE][MAX_SIZE], int *size) {
    // Reads a relation from the user as ordered pairs and stores it in a matrix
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

void meet(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the meet of two relations
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] & B[i][j];
        }
    }
}

void join(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the join of two relations
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] | B[i][j];
        }
    }
}

void booleanProduct(int A[MAX_SIZE][MAX_SIZE], int B[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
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

void complement(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the complement of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = !A[i][j];
        }
    }
}

void transpose(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Computes the transpose of a relation
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[j][i] = A[i][j];
        }
    }
}

// Function to check if a relation is reflexive
bool isReflexive(int A[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        // If any diagonal element is 0, the relation is not reflexive
        if (A[i][i] == 0) return false;
    }
    // If all diagonal elements are 1, the relation is reflexive
    return true;
}

// Function to check if a relation is symmetric
bool isSymmetric(int A[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If any pair of symmetric elements are not equal, the relation is not symmetric
            if (A[i][j] != A[j][i]) return false;
        }
    }
    // If all pairs of symmetric elements are equal, the relation is symmetric
    return true;
}

// Function to check if a relation is antisymmetric
bool isAntisymmetric(int A[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If any pair of symmetric elements are both 1 and i is not equal to j, the relation is not antisymmetric
            if (i != j && A[i][j] && A[j][i]) return false;
        }
    }
    // If no such pair of symmetric elements exist, the relation is antisymmetric
    return true;
}

// Function to check if a relation is transitive
bool isTransitive(int A[MAX_SIZE][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If there exists a pair (i, j) in the relation
            if (A[i][j]) {
                for (int k = 0; k < size; k++) {
                    // If there exists another pair (j, k) in the relation but not (i, k), the relation is not transitive
                    if (A[j][k] && !A[i][k]) return false;
                }
            }
        }
    }
    // If no such pairs exist, the relation is transitive
    return true;
}

// Function to compute the reflexive closure of a relation
void reflexiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Copy the relation A to C
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    // Add all self-loops to make the relation reflexive
    for (int i = 0; i < size; i++) {
        C[i][i] = 1;
    }
}

// Function to compute the symmetric closure of a relation
void symmetricClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Copy the relation A to C
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    // If (i, j) is in the relation, add (j, i) to make the relation symmetric
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (C[i][j]) C[j][i] = 1;
        }
    }
}

// Function to compute the transitive closure of a relation
void transitiveClosure(int A[MAX_SIZE][MAX_SIZE], int C[MAX_SIZE][MAX_SIZE], int size) {
    // Copy the relation A to C
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j];
        }
    }
    // If (i, k) and (k, j) are in the relation, add (i, j) to make the relation transitive
    for (int k = 0; k < size; k++) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                C[i][j] |= (C[i][k] & C[k][j]);
            }
        }
    }
}
