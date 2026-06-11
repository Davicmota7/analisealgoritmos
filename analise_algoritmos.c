#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// --- Algoritmos de Ordenação ---

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (i = 0; i < n1; i++) L[i] = arr[l + i];
    for (j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { arr[k] = L[i]; i++; } 
        else { arr[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        mergeSort(arr, l, r);
    }
}

void swap(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// --- Funções Auxiliares ---

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = source[i];
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 20000; // Valores aleatórios
    }
}

// Função para medir e imprimir o tempo de execução
void measureAndPrintTime(void (*sortFunc)(int[], int), int arr[], int n, const char* name) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    
    // Converte para milissegundos para ser representativo ao ser humano
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC * 1000.0; 
    printf("%-12s | %d elementos | Tempo: %.3f ms\n", name, n, time_taken);
}

// Wrappers para os algoritmos que precisam de mais parâmetros
void runMergeSort(int arr[], int n) { mergeSort(arr, 0, n - 1); }
void runQuickSort(int arr[], int n) { quickSort(arr, 0, n - 1); }

int main() {
    srand(time(NULL));
    
    int sizes[] = {100, 300, 500, 1000, 10000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("--- Teste de Execucao de Algoritmos (Tempos em ms) ---\n");

    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        int* originalArr = (int*)malloc(n * sizeof(int));
        int* testArr = (int*)malloc(n * sizeof(int));

        generateRandomArray(originalArr, n);

        printf("\n--- Testando para %d elementos ---\n", n);

        // Bubble Sort
        copyArray(originalArr, testArr, n);
        measureAndPrintTime(bubbleSort, testArr, n, "Bubble Sort");

        // Merge Sort
        copyArray(originalArr, testArr, n);
        measureAndPrintTime(runMergeSort, testArr, n, "Merge Sort");

        // Quick Sort
        copyArray(originalArr, testArr, n);
        measureAndPrintTime(runQuickSort, testArr, n, "Quick Sort");

        free(originalArr);
        free(testArr);
    }

    return 0;
}
