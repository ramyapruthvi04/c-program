#include <stdio.h>
#include <string.h>

#define MAX 100

struct Patient {
    char name[50];
    int severity;
};

struct Patient heap[MAX];
int size = 0;

// Admit patient
void admitPatient() {
    struct Patient p;
    int i;

    if (size == MAX) {
        printf("Heap is full!\n");
        return;
    }

    printf("Enter patient name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter severity score (1-10): ");
    scanf("%d", &p.severity);

    if (p.severity < 1 || p.severity > 10) {
        printf("Invalid severity score!\n");
        return;
    }

    i = size;
    heap[i] = p;
    size++;

    // Heapify up
    while (i > 0 && heap[(i - 1) / 2].severity < heap[i].severity) {
        struct Patient temp = heap[i];
        heap[i] = heap[(i - 1) / 2];
        heap[(i - 1) / 2] = temp;

        i = (i - 1) / 2;
    }

    printf("Patient admitted successfully!\n");
}

// Treat highest priority patient
void treatNextPatient() {
    int i = 0, largest;
    struct Patient temp;

    if (size == 0) {
        printf("No patients waiting!\n");
        return;
    }

    printf("Treating Patient: %s\n", heap[0].name);
    printf("Severity Score: %d\n", heap[0].severity);

    heap[0] = heap[size - 1];
    size--;

    // Heapify down
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        largest = i;

        if (left < size &&
            heap[left].severity > heap[largest].severity) {
            largest = left;
        }

        if (right < size &&
            heap[right].severity > heap[largest].severity) {
            largest = right;
        }

        if (largest == i)
            break;

        temp = heap[i];
        heap[i] = heap[largest];
        heap[largest] = temp;

        i = largest;
    }

    printf("Patient treated successfully!\n");
}

// Display waiting patients
void displayPatients() {
    int i;

    if (size == 0) {
        printf("No patients waiting!\n");
        return;
    }

    printf("\nWaiting Patients:\n");

    for (i = 0; i < size; i++) {
        printf("Name: %s | Severity: %d\n",
               heap[i].name, heap[i].severity);
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n--- HOSPITAL EMERGENCY ROOM ---\n");
        printf("1. Admit Patient\n");
        printf("2. Treat Next Patient\n");
        printf("3. Display Patients\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                admitPatient();
                break;

            case 2:
                treatNextPatient();
                break;

            case 3:
                displayPatients();
                break;

            case 4:
                printf("Exiting Program...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}