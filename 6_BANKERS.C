#include<stdio.h>
#include<conio.h>
#define P 5
#define R 3

void main()
{
	int allocation[P][R]={{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
	int max[P][R]={{7,5,3},{3,2,2},{9,0,2},{4,2,2},{5,3,3}};
	int available[R]={3,3,2};
	int need[P][R];
	int work[R];
	int safe[P];
	int finish[P]={0};
	int found;
	int i,j,count=0;
	clrscr();

	for(i=0;i<P;i++)
	{
		for(j=0;j<R;j++)
		{
			need[i][j] = max[i][j] - allocation[i][j];
		}
	}

	for(j=0;j<R;j++)
	{
		work[j] = available[j];
	}


	while(count < P)
	{
		found = 0;

		for(i=0;i<P;i++)
		{
			if(finish[i] == 0)
			{
				int canfinish = 1;

				for(j=0;j<R;j++)
				{
					if(need[i][j] > work[j])
					{
						canfinish=0;
						break;
					}
				}

				if(canfinish == 1)
				{
					for(j=0;j<R;j++)
					{
						work[j] += allocation[i][j];
					}

					safe[count] = i;
					count++;
					finish[i] = 1;
					found = 1;

				}

			}
		}

		if(found == 0)
			break;
	}

	if (count == P)
	{
		printf("\nSystem is in safe state.");
		printf("\nSafe Sequence : ");

		for(i=0;i<P;i++)
		{
			printf("P%d",safe[i]+1);

				printf("-->");
		}
	}

	else
	{
		printf("\nSyatem is in an unsafe state.\nThere is no complete safe sequence.");

	}

	getch();

}







