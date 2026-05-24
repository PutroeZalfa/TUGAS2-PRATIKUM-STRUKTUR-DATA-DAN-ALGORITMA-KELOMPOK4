#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BASIC_DATA 1000
#define MAX_WORDS 10000       
#define MAX_WORD_LENGTH 50   
#define DISPLAY_LIMIT 15     

void generateRandomData(int arr[], int n);
void shuffleData(int arr[], int n);
void printArray(int arr[], int n, int limit);
void copyArray(int source[], int target[], int n);

int readDataset(char words[][MAX_WORD_LENGTH]);
void shuffleStringData(char arr[][MAX_WORD_LENGTH], int n);
void printStringArray(char arr[][MAX_WORD_LENGTH], int n, int limit);
void copyStringArray(char source[][MAX_WORD_LENGTH], char target[][MAX_WORD_LENGTH], int n);

void bubbleSort(int arr[], int n);
void insertionSort(int arr[], int n);
void selectionSort(int arr[], int n);

void merge(char arr[][MAX_WORD_LENGTH], int l, int m, int r);
void mergeSortStr(char arr[][MAX_WORD_LENGTH], int l, int r);
int partition(char arr[][MAX_WORD_LENGTH], int low, int high);
void quickSortStr(char arr[][MAX_WORD_LENGTH], int low, int high);
void shellSortStr(char arr[][MAX_WORD_LENGTH], int n);

void menuAdvanceSorting(char original_words[][MAX_WORD_LENGTH], int total_words);

int main() {
    int main_choice, basic_choice;
    int original_data[MAX_BASIC_DATA];
    int active_data[MAX_BASIC_DATA];
    clock_t start, end;
    double cpu_time_used;

    char original_words[MAX_WORDS][MAX_WORD_LENGTH];
    int total_words = 0;

    srand(time(NULL));
    generateRandomData(original_data, MAX_BASIC_DATA);
    total_words = readDataset(original_words);

    do {
        printf("\n=================================");
        printf("\nMENU UTAMA\n");
        printf("1. Sorting Dasar\n");
        printf("2. Advance Sorting\n");
        printf("3. Keluar\n");
        printf("=================================\n");
        printf("Pilih menu: ");
        if (scanf("%d", &main_choice) != 1) {
            printf("Input harus berupa angka!\n");
            break;
        }

        switch(main_choice) {
            case 1:
                do {
                    printf("\n=================================");
                    printf("\n= SORTING DASAR\n");
                    printf("1. Bubble Sort\n");
                    printf("2. Insertion Sort\n");
                    printf("3. Selection Sort\n");
                    printf("4. Kembali\n");
                    printf("=================================\n");
                    printf("Pilih metode: ");
                    scanf("%d", &basic_choice);

                    if (basic_choice >= 1 && basic_choice <= 3) {
                        copyArray(original_data, active_data, MAX_BASIC_DATA);
                        shuffleData(active_data, MAX_BASIC_DATA);

                        printf("\n--- Data SEBELUM Sorting (Diacak) ---\n");
                        printArray(active_data, MAX_BASIC_DATA, DISPLAY_LIMIT);

                        start = clock(); 
                        if (basic_choice == 1) bubbleSort(active_data, MAX_BASIC_DATA);
                        else if (basic_choice == 2) insertionSort(active_data, MAX_BASIC_DATA);
                        else if (basic_choice == 3) selectionSort(active_data, MAX_BASIC_DATA);
                        end = clock(); 

                        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

                        printf("\n--- Data SETELAH Sorting (Ascending) ---\n");
                        printArray(active_data, MAX_BASIC_DATA, DISPLAY_LIMIT);

                        printf("\n[INFO] Waktu eksekusi proses sorting: %f detik\n", cpu_time_used);
                    }
                } while(basic_choice != 4);
                break;

            case 2:
                if (total_words == 0) {
                    printf("\n[ERROR] Dataset kata 'words.txt' tidak ditemukan atau kosong!\n");
                } else {
                    menuAdvanceSorting(original_words, total_words);
                }
                break;

            case 3:
                printf("\nKeluar dari program. Terima kasih!\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
        }
    } while(main_choice != 3);

    return 0;
}

void generateRandomData(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = (rand() % 5000) + 1;
    }
}

void shuffleData(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int n, int limit) {
    for(int i = 0; i < limit && i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("... (Menampilkan %d data pertama dari %d total data)\n", limit, n);
}

void copyArray(int source[], int target[], int n) {
    for(int i = 0; i < n; i++) target[i] = source[i];
}

int readDataset(char words[][MAX_WORD_LENGTH]) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        return 0;
    }
    int count = 0;
    while (count < MAX_WORDS && fscanf(file, "%s", words[count]) != EOF) {
        count++;
    }
    fclose(file);
    return count; 
}

void shuffleStringData(char arr[][MAX_WORD_LENGTH], int n) {
    char temp[MAX_WORD_LENGTH];
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        strcpy(temp, arr[i]);
        strcpy(arr[i], arr[j]);
        strcpy(arr[j], temp);
    }
}

void printStringArray(char arr[][MAX_WORD_LENGTH], int n, int limit) {
    for(int i = 0; i < limit && i < n; i++) {
        printf("%s\n", arr[i]);
    }
    printf("... (Menampilkan %d data pertama dari %d total data)\n", limit, n);
}

void copyStringArray(char source[][MAX_WORD_LENGTH], char target[][MAX_WORD_LENGTH], int n) {
    for(int i = 0; i < n; i++) {
        strcpy(target[i], source[i]);
    }
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n) {
    int key, j;
    for (int i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
    int min_idx;
    for (int i = 0; i < n-1; i++) {
        min_idx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void menuAdvanceSorting(char original_words[][MAX_WORD_LENGTH], int total_words) {
    int adv_choice;
    char active_words[MAX_WORDS][MAX_WORD_LENGTH];
    clock_t start, end;
    double cpu_time_used;

    do {
        printf("\n=================================");
        printf("\n= ADVANCE SORTING\n");
        printf("1. Merge Sort\n");
        printf("2. Quick Sort\n");
        printf("3. Shell Sort\n");
        printf("4. Kembali\n");
        printf("=================================\n");
        printf("Pilih metode: ");
        scanf("%d", &adv_choice);

        if(adv_choice >= 1 && adv_choice <= 3) {
            copyStringArray(original_words, active_words, total_words);
            shuffleStringData(active_words, total_words);

            printf("\n--- Data String SEBELUM Sorting (Diacak) ---\n");
            printStringArray(active_words, total_words, DISPLAY_LIMIT);

            start = clock(); 
            if(adv_choice == 1) {
                mergeSortStr(active_words, 0, total_words - 1);
            } else if(adv_choice == 2) {
                quickSortStr(active_words, 0, total_words - 1);
            } else if(adv_choice == 3) {
                shellSortStr(active_words, total_words);
            }
            end = clock(); 
            cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

            printf("\n--- Data String SETELAH Sorting (Ascending) ---\n");
            printStringArray(active_words, total_words, DISPLAY_LIMIT);

            printf("\n[INFO] Waktu eksekusi proses sorting: %f detik\n", cpu_time_used);
        }
    } while(adv_choice != 4);
}

void merge(char arr[][MAX_WORD_LENGTH], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    char **L = (char **)malloc(n1 * sizeof(char *));
    char **R = (char **)malloc(n2 * sizeof(char *));
    for (i = 0; i < n1; i++) L[i] = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
    for (j = 0; j < n2; j++) R[j] = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));

    for (i = 0; i < n1; i++) strcpy(L[i], arr[l + i]);
    for (j = 0; j < n2; j++) strcpy(R[j], arr[m + 1 + j]);

    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        if (strcmp(L[i], R[j]) <= 0) {
            strcpy(arr[k], L[i]);
            i++;
        } else {
            strcpy(arr[k], R[j]);
            j++;
        }
        k++;
    }

    while (i < n1) {
        strcpy(arr[k], L[i]);
        i++; k++;
    }
    while (j < n2) {
        strcpy(arr[k], R[j]);
        j++; k++;
    }

    for (i = 0; i < n1; i++) free(L[i]);
    for (j = 0; j < n2; j++) free(R[j]);
    free(L); free(R);
}

void mergeSortStr(char arr[][MAX_WORD_LENGTH], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortStr(arr, l, m);
        mergeSortStr(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(char arr[][MAX_WORD_LENGTH], int low, int high) {
    char pivot[MAX_WORD_LENGTH];
    strcpy(pivot, arr[high]);
    int i = (low - 1);
    char temp[MAX_WORD_LENGTH];

    for (int j = low; j <= high - 1; j++) {
        if (strcmp(arr[j], pivot) < 0) {
            i++;
            strcpy(temp, arr[i]);
            strcpy(arr[i], arr[j]);
            strcpy(arr[j], temp);
        }
    }
    strcpy(temp, arr[i + 1]);
    strcpy(arr[i + 1], arr[high]);
    strcpy(high[arr], temp); // PERBAIKAN: Memastikan indeks array benar
    return (i + 1);
}

void quickSortStr(char arr[][MAX_WORD_LENGTH], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortStr(arr, low, pi - 1);
        quickSortStr(arr, pi + 1, high);
    }
}

void shellSortStr(char arr[][MAX_WORD_LENGTH], int n) {
    char temp[MAX_WORD_LENGTH];
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i += 1) {
            strcpy(temp, arr[i]);
            int j;
            for (j = i; j >= gap && strcmp(arr[j - gap], temp) > 0; j -= gap) {
                strcpy(arr[j], arr[j - gap]);
            }
            strcpy(arr[j], temp);
        }
    }
}