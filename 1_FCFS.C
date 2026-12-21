#include<stdio.h>
#include<conio.h>

void main()
{
	int i,j,n,t=0,temp;
	int at[20],bt[20],ct[20],tat[20],wt[20];
	float sumtat=0,sumwt=0;
	clrscr();

	printf("\nEnter no of processes : ");
	scanf("%d", &n);

	for(i=0;i<n;i++)
	{
		printf("\nEnter P%d Arrival and Burst time : ",i+1);
		scanf("%d %d",&at[i] , &bt[i]);

	}

	for(i=0;i<n-1;i++)
	{
		for(j=0;j<n-1-i;j++)
		{
			if(at[j] > at[j+1])
			{
				temp = at[j];
				at[j] = at[j+1];
				at[j+1] = temp;

				temp = bt[j];
				bt[j] = bt[j+1];
				bt[j+1] = temp;
			}
		}
	}

	for(i=0;i<n;i++)
	{
		if(t < at[i])
			t=at[i];

		t = t+bt[i];
		ct[i] = t;
		tat[i] = ct[i] - at[i];
		wt[i] = tat[i] - bt[i];

		sumtat += tat[i];
		sumwt += wt[i];
	}

	printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n\n");

	for(i=0;i<n;i++)
		printf("%d\t%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],ct[i],tat[i],wt[i]);

	printf("\nAverage TAT ==> %.2f",sumtat/n);
	printf("\nAverage WT ==> %.2f",sumwt/n);

	getch();
}