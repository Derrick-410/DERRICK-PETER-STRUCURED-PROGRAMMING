#include <stdio.h>

#define BUFFER_SIZE 5  // Can be changed to 10 or any fixed size

int buffer[BUFFER_SIZE];
int head = 0;   // Points to the next write position
int count = 0;  // Number of valid samples stored

void insertSample(int value) {
    buffer[head] = value;
    head = (head + 1) % BUFFER_SIZE;
    if (count < BUFFER_SIZE) {
        count++;
    }
}

void printSamples() {
    if (count == 0) {
        printf("Buffer is empty.\n");
        return;
    }

    int start = (count < BUFFER_SIZE) ? 0 : head;
    printf("Stored samples (oldest -> newest): ");
    for (int i = 0; i < count; i++) {
        int index = (start + i) % BUFFER_SIZE;
        printf("%d ", buffer[index]);
    }
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n1. Insert sensor reading\n");
        printf("2. Print stored samples\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter sensor value: ");
            scanf("%d", &value);
            insertSample(value);
        } else if (choice == 2) {
            printSamples();
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid option.\n");
        }
    }

    return 0;
}
