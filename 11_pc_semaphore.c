#include <stdio.h>
#define SIZE 3

int buffer[SIZE];
int front = 0, rear = 0, item = 1, count = 0;
int empty = SIZE, full = 0, mutex = 1;

void wait_sem(int *s) { *s = *s - 1; }
void signal_sem(int *s) { *s = *s + 1; }

void status()
{
    printf("  [empty=%d full=%d mutex=%d]\n",
           empty, full, mutex);
}

void produce()
{
    if (empty == 0)
    {
        printf("  Producer BLOCKED: no empty slot.\n");
        return;
    }

    wait_sem(&empty);
    wait_sem(&mutex);

    buffer[rear] = item;
    printf("  Produced item %d\n", item);
    item++;
    rear = (rear + 1) % SIZE;
    count++;

    signal_sem(&full);
    signal_sem(&mutex);

    status();
}

void consume()
{
    if (full == 0)
    {
        printf("  Consumer BLOCKED: no full slot.\n");
        return;
    }

    wait_sem(&full);
    wait_sem(&mutex);

    printf("  Consumed item %d\n", buffer[front]);
    front = (front + 1) % SIZE;
    count--;

    signal_sem(&mutex);
    signal_sem(&empty);

    status();
}

void display()
{
    int i, k = front;

    printf("  Buffer: ");
    for (i = 0; i < count; i++)
    {
        printf("%d ", buffer[k]);
        k = (k + 1) % SIZE;
    }
    printf("| items = %d\n", count);
}

int main()
{
    int ch;
    do
    {
        printf("1.Produce 2.Consume 3.Status 4.Display 5.Exit: ");
        scanf("%d", &ch);
        if (ch == 1)
            produce();
        else if (ch == 2)
            consume();
        else if (ch == 3)
            status();
        else if (ch == 4)
            display();
    } while (ch != 5);

    return 0;
}
