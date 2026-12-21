#include<stdio.h>
#include<conio.h>
#define max_page 100
#define max_frame 20

void printframe(int frames[],int fc)
{
	int i;
	printf("[ ");

	for(i=0;i<fc;i++)
	{
		if(frames[i] == -1)
			printf("- ");

		else
			printf("%d ",frames[i]);
	}

	printf("]");
}


void LRU(int pages[],int n,int fc)
{
	int frames[max_frame],lastused[max_frame],i,j,hit=0,fault=0,clock=0;

	for(i=0;i<fc;i++)
	{
		frames[i] = -1;
		lastused[i] = -1;
	}

	printf("\n=====LRU=====\n\n");

	for(i=0;i<n;i++)
	{
		int page = pages[i];
		int found=-1;
		clock++;

		for(j=0;j<fc;j++)
		{
			if(frames[j] == page)
			{
				found = j;
				break;
			}
		}

		if(found != -1)
		{
			hit++;
			lastused[found]=clock;
			printf("Page %d : HIT   ",page);
		}

		else
		{
			int victim=-1;
			fault++;

			for(j=0;j<fc;j++)
			{
				if(frames[j] == -1)
				{
					victim = j;
					break;
				}
			}

			if(victim == -1)
			{
				victim = 0;

				for(j=1;j<fc;j++)
				{
					if(lastused[j] < lastused[victim])
					{
						victim = j;
					}
				}
			}

			frames[victim] = page;
			lastused[victim] = clock;
			printf("Page %d : Fault ",page);
		}

		printframe(frames,fc);
		printf("\n");
	}

	printf("\nTotal HIT = %d, FAULT = %d",hit,fault);
}


void main()
{
	int pages[max_frame],framecount,n,i;
	clrscr();

	printf("\nEnter number of page references (1-%d) :",max_page);
	scanf("%d",&n);

	if(n<1 || n>max_page)
	{
		printf("\nInvalid Page References!!");
		getch();
		exit();
	}

	printf("\nEnter %d page number seperate by space : ",n);

	for(i=0;i<n;i++)
		scanf("%d", &pages[i]);

	printf("\nEnter number of frames (1-%d) :",max_frame);
	scanf("%d",&framecount);

	if(framecount < 1 || framecount>max_frame)
	{
		printf("\nInvalid Framecount!!!");
		getch();
		exit();
	}

	LRU(pages,n,framecount);

	getch();

}