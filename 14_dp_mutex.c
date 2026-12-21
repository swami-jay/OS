#include <stdio.h>
#define N 5

int forks[N];
int state[N];

void pick(int p)
{
    int left = p, right = (p + 1) % N;

    if (state[p] == 1)
    {
        printf("  P%d is already eating.\n", p + 1);
        return;
    }

    if (forks[left] == 1)
    {
        printf("  P%d waits: fork %d is locked.\n", p + 1, left + 1);
        return;
    }

    forks[left] = 1;

    if (forks[right] == 1)
    {
        forks[left] = 0;

        printf("  P%d waits: fork %d is locked.\n",
               p + 1, right + 1);

        printf("  P%d unlocks fork %d (no deadlock).\n",
               p + 1, left + 1);

        return;
    }

    forks[right] = 1;
    state[p] = 1;

    printf("  P%d locks forks %d,%d: EATING.\n", p + 1, left + 1, right + 1);
}

void put(int p)
{
    if (state[p] != 1)
    {
        printf("  P%d is not eating.\n", p + 1);
        return;
    }

    forks[p] = 0;
    forks[(p + 1) % N] = 0;
    state[p] = 0;

    printf("  P%d unlocks forks, THINKING.\n", p + 1);
}

void show()
{
    int i;

    for(i = 0; i < N; i++)
    {
        printf("\nP%d: ", i + 1);

        if(state[i] == 1)
            printf("EATING");
        else
            printf("THINKING");

        if(forks[i] == 1)
            printf(" | Fork %d: LOCKED", i + 1);
        else
            printf(" | Fork %d: FREE", i + 1);
    }

    printf("\n");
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
                {
                    printf("Invalid number.\n");
                }
                else if (ch == 1)
                {
                    pick(p - 1);
                }
                else
                {
                    put(p - 1);
                }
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
