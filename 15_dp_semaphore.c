#include <stdio.h>
#define N 5

int forks[N] = {1, 1, 1, 1, 1};
int state[N];

char *names[3] = {"THINKING", "HUNGRY  ", "EATING  "};

void wait_sem(int *s)
{
    *s = *s - 1;
}

void signal_sem(int *s)
{
    *s = *s + 1;
}

void test(int p)
{
    int left = p, right = (p + 1) % N;

    if (state[p] == 1 && forks[left] && forks[right])

    {
        wait_sem(&forks[left]);
        wait_sem(&forks[right]);

        state[p] = 2;

        printf("  P%d gets forks %d,%d: EATING.\n",
               p + 1, left + 1, right + 1);
    }
}

void pick(int p)
{
    if (state[p] != 0)
    {
        printf("  P%d is already hungry or eating.\n", p + 1);
        return;
    }

    state[p] = 1;

    printf("  P%d is HUNGRY.\n", p + 1);

    test(p);

    if (state[p] == 1)
        printf("  P%d BLOCKED: forks not free.\n", p + 1);
}

void put(int p)
{

    if (state[p] != 2)
    {
        printf("  P%d is not eating.\n", p + 1);
        return;
    }

    signal_sem(&forks[p]);
    signal_sem(&forks[(p + 1) % N]);

    state[p] = 0;

    printf("  P%d puts down forks, THINKING.\n", p + 1);

    test((p + N - 1) % N);
    test((p + 1) % N);
}

void show()
{
    int i;

    for (i = 0; i < N; i++)
    {
        printf("  P%d %s fork%d=%d\n", i + 1, names[state[i]], i + 1, forks[i]);
    }
}

int main()
{
    int ch, p;

    do
    {
        printf("\n1. Pick up");
        printf("\n2. Put down");
        printf("\n3. Show");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
            case 2:
                printf("Philosopher (1-5): ");
                scanf("%d", &p);

                if (p < 1 || p > N)
                    printf("  Invalid number.\n");

                else if (ch == 1)
                    pick(p - 1);

                else
                    put(p - 1);

                break;

            case 3:
                show();
                break;

            case 4:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (ch != 4);

    return 0;
}
