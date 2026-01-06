#include <stdio.h>
#include <string.h>
#include <time.h>
typedef struct 
{
    int p_id;
    char processName[50];
    int priority;
    int burstTime;
} Process;
Process table[100];
int count = 0;
void swap(Process *a, Process *b) 
{
    Process temp= *a;
    *a = *b;
    *b = temp;
}
void addProcess() {
    printf("\nEnter p_id: ");
    scanf("%d", &table[count].p_id);
    printf("Enter Process Name: ");
    scanf("%s", table[count].processName);
    printf("Enter Priority: ");
    scanf("%d", &table[count].priority);
    printf("Enter Burst Time: ");
    scanf("%d", &table[count].burstTime);
    count++;
    printf("\nProcess Added Successfully!\n");
}
void displayTable() {
    if (count == 0) {
        printf("\nNo processes available!\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %-10s\n", "p_id", "Name", "Priority", "Burst");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-20s %-10d %-10d\n",
               table[i].p_id, table[i].processName,
               table[i].priority, table[i].burstTime);
    }
}
void bubbleSort() {
    int comparisons = 0, swaps = 0;
    clock_t start = clock();

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            comparisons++;
            if (table[j].priority > table[j + 1].priority) {
                swap(&table[j], &table[j + 1]);
                swaps++;
            }
        }
    }
    clock_t end = clock();
    printf("\nBubble Sort Completed!\n");
    printf("Comparisons: %d, Swaps: %d, Time: %.6f sec\n",
           comparisons, swaps,
           (double)(end - start) / CLOCKS_PER_SEC);
}
void insertionSort() {
    int comparisons = 0, swaps = 0;
    clock_t start = clock();
    for (int i = 1; i < count; i++) {
        Process key = table[i];
        int j = i - 1;
        while (j >= 0 && table[j].p_id > key.p_id) {
            comparisons++;
            table[j + 1] = table[j];
            swaps++;
            j--;
        }
        table[j + 1] = key;
    }
    clock_t end = clock();
    printf("\nInsertion Sort Completed!\n");
    printf("Comparisons: %d, Moves: %d, Time: %.6f sec\n",
           comparisons, swaps,
           (double)(end - start) / CLOCKS_PER_SEC);
}

void shellSort() {
    int comparisons = 0, swaps = 0;
    clock_t start = clock();

    for (int gap = count / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < count; i++) {
            Process temp = table[i];
            int j;

            for (j = i; j >= gap && table[j - gap].burstTime > temp.burstTime; j -= gap) {
                comparisons++;
                table[j] = table[j - gap];
                swaps++;
            }
            table[j] = temp;
        }
    }

    clock_t end = clock();
    printf("\nShell Sort Completed!\n");
    printf("Comparisons: %d, Moves: %d, Time: %.6f sec\n",
           comparisons, swaps,
           (double)(end - start) / CLOCKS_PER_SEC);
}

void linearSearch() {
    int p_id;
    printf("\nEnter P_ID to search: ");
    scanf("%d", &p_id);

    int comparisons = 0;
    clock_t start = clock();

    for (int i = 0; i < count; i++) {
        comparisons++;
        if (table[i].p_id == p_id) {
            clock_t end = clock();
            printf("\nProcess Found!\n");
            printf("P_ID: %d, Name: %s, Priority: %d, Burst: %d\n",
                   table[i].p_id, table[i].processName,
                   table[i].priority, table[i].burstTime);

            printf("Comparisons: %d, Time: %.6f sec\n",
                   comparisons,
                   (double)(end - start) / CLOCKS_PER_SEC);
            return;
        }
    }

    printf("\nProcess Not Found!\n");
}

void binarySearch() {
    int p_id;
    printf("\nEnter P_ID to search: ");
    scanf("%d", &p_id);

    int low = 0, high = count - 1, comparisons = 0;
    clock_t start = clock();

    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;

        if (table[mid].p_id == p_id) {
            clock_t end = clock();
            printf("\nProcess Found!\n");
            printf("P_ID: %d, Name: %s, Priority: %d, Burst: %d\n",
                   table[mid].p_id, table[mid].processName,
                   table[mid].priority, table[mid].burstTime);

            printf("Comparisons: %d, Time: %.6f sec\n",
                   comparisons,
                   (double)(end - start) / CLOCKS_PER_SEC);
            return;
        }
        else if (p_id < table[mid].p_id)
            high = mid - 1;
        else
            low = mid + 1;
    }

    printf("\nProcess Not Found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n================ PROCESS MANAGER ================\n");
        printf("1. Add Process\n");
        printf("2. Display Table\n");
        printf("3. Bubble Sort (Priority)\n");
        printf("4. Insertion Sort (P_ID)\n");
        printf("5. Shell Sort (Burst Time)\n");
        printf("6. Linear Search (P_ID)\n");
        printf("7. Binary Search (P_ID)\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: addProcess(); break;
        case 2: displayTable(); break;
        case 3: bubbleSort(); break;
        case 4: insertionSort(); break;
        case 5: shellSort(); break;
        case 6: linearSearch(); break;
        case 7: insertionSort(); binarySearch(); break; 
        case 8: return 0;
        default: printf("\nInvalid Choice!\n");
        }
    }
}
