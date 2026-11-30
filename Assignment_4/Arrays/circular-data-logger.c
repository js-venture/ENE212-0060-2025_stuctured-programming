#include <stdio.h>
#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int head = 0;
int count = 0;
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
    int oldestIndex = (count == BUFFER_SIZE) ? head : 0;

    printf("Stored samples (oldest -> newest): ");
    for (int i = 0; i < count; i++) {
        int index = (oldestIndex + i) % BUFFER_SIZE;
        printf("%d ", buffer[index]);
    }
    printf("\n");
}
int main() {
    int value;

    printf("Circular Data Logger (Buffer Size: %d)\n", BUFFER_SIZE);
    printf("Enter sensor values (enter -1 to stop):\n");

    while (1) {
        printf("Enter value: ");
        if (scanf("%d", &value) != 1 || value == -1) {
            break;
        }

        insertSample(value);
        printSamples();
    }

    return 0;
}
