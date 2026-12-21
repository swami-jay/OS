#include<stdio.h>
#include<conio.h>

void main()
{
	int n,i,j,t=0,done=0,temp,pick,min;
	int at[20],bt[20],ct[20],tat[20],wt[20],fin[20]={0};
	float sumTat=0,sumWt=0;
	clrscr();

	printf("\Enter no of processes : ");
	scanf("%d", &n);

	for(i=0;i<n;i++)
	{
		printf("\nEnter P%d arrival time and brust time : ",i+1);
		scanf("%d %d",&at[i],&bt[i]);
	}

	while(done < n)
	{
		pick=-1;
		min=9999;

		for(i=0;i<n;i++)
		{
			if(fin[i] == 0 && at[i] <= t && bt[i] < min)
			{
				min = bt[i];
				pick = i;
			}
		}

		if(pick == -1)
		{
			t++;
			continue;
		}

		t = t + bt[pick];
		ct[pick] = t;

		tat[pick] = ct[pick] - at[pick];
		wt[pick] = tat[pick] - bt[pick];

		sumTat += tat[pick];
		sumWt += wt[pick];

		done++;
		fin[pick] = 1;

		printf("\nt=%d : P%d Finished",t,pick+1);
	}


	printf("\n\nPID\tAT\tBT\tCT\tTAT\tWt\n");

	for(i=0;i<n;i++)
	{
		printf("\nP%d\t%d\t%d\t%d\t%d\t%d",i+1,at[i],bt[i],ct[i],tat[i],wt[i]);

	}

	printf("\nAverage TAT ==> %.2f",sumTat/n);
	printf("\nAverage WT ==>  %.2f",sumWt/n);

	getch();
}