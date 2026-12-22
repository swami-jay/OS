#include <stdio.h>

int main()
{
    int sharedCounter;
    int p1Local, p2Local;
    int mutex;

    sharedCounter = 0;
    mutex = 0;

    printf("RACE CONDITION DEMONSTRATION\n");
    printf("----------------------------\n");

    /* Unsafe interleaving: both processes read before writing. */
    p1Local = sharedCounter;
    printf("\nP1 reads counter = %d", p1Local);

    p2Local = sharedCounter;
    printf("\nP2 reads counter = %d", p2Local);

    p1Local = p1Local + 1;
    p2Local = p2Local + 1;

    sharedCounter = p1Local;
    printf("\nP1 writes counter = %d", sharedCounter);

    sharedCounter = p2Local;
    printf("\nP2 writes counter = %d", sharedCounter);

    printf("\nFinal counter without mutex = %d", sharedCounter);
    printf("\nExpected counter = 2");

    /* Reset and perform protected updates. */
    sharedCounter = 0;
    printf("\n\nMUTEX PROTECTION DEMONSTRATION\n");
    printf("----------------------------\n");

    if (mutex == 0)
    {
        mutex = 1;              /* lock */
        printf("\nP1 enters critical section");
        sharedCounter = sharedCounter + 1;
        printf("\nP1 updates counter = %d", sharedCounter);
        mutex = 0;              /* unlock */
        printf("\nP1 leaves critical section");
    }

    if (mutex == 0)
    {
        mutex = 1;              /* lock */
        printf("\nP2 enters critical section");
        sharedCounter = sharedCounter + 1;
        printf("\nP2 updates counter = %d", sharedCounter);
        mutex = 0;              /* unlock */
        printf("\nP2 leaves critical section");
    }

    printf("\nFinal counter with mutex = %d", sharedCounter);
    
    return 0;
}
