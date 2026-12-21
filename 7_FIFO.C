#include<stdio.h>
#include<conio.h>
#define max_page 100
#define max_frame 20


void printframe(int frames[],int framecount)
{
	int i;

	printf("[ ");

	for(i=0;i<framecount;i++)
	{
		if(frames[i] == -1)
			printf("- ");

		else
			printf("%d ",frames[i]);
	}

	printf("]");
}

int findpage(int frames[],int framecount,int page)
{
	int i;

	for(i=0;i<framecount;i++)
	{
		if(frames[i] == page)
			return 1;
	}

	return 0;
}

void fifo(int pages[],int n,int framecount)
{
	int frames[max_frame],i,j,pointer=0,hit=0,fault=0;

	for(i=0;i<framecount;i++)
		frames[i] = -1;

	printf("\n====FIFO====\n");

	for(i=0;i<n;i++)
	{
		int page=pages[i];

		if(findpage(frames,framecount,page))
		{
			hit++;
			printf("Page %d : HIT    ",page);
		}

		else
		{
			fault++;
			frames[pointer] = page;
			pointer = (pointer+1)%framecount;
			printf("Page %d : Fault  ",page);
		}

		printframe(frames,framecount);
		printf("\n");
	}

	printf("\nFIFO totals : Page Hits = %d, Faults = %d",hit,fault);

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

	fifo(pages,n,framecount);

	getch();

}