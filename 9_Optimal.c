#include<stdio.h>
#define mp 100
#define mf 20

void printframe(int frames[], int fc)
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

int findpage(int frames[],int fc,int page)
{
    int i;

    for(i=0;i<fc;i++)
    {
        if(frames[i] == page)
            return 1;
    }

    return 0;
}

void runOptimal(int pages[],int n,int fc)
{
    int frames[mf],i,j,k,hit=0,fault=0,nextuse;

    for(i=0;i<fc;i++)
        frames[i] = -1;

    for(i=0;i<n;i++)
    {
        int page = pages[i];

        if(findpage(frames,fc,page))
        {
            hit++;
            printf("Page %d : HIT   ",page);
        }

        else
        {
            int victim = -1,farthest = -1;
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
                for(j=0;j<fc;j++)
                {
                    nextuse=n;

                    for(k=i+1;k<n;k++)
                    {
                        if(pages[k] == frames[j])
                        {
                            nextuse = k;
                            break;
                        }
                    }
                    
                    if(nextuse > farthest)
                    {
                        farthest = nextuse;
                        victim = j;
                    }
                }
            }
            frames[victim] = page;
            printf("Page %d : FAULT ",page);
        }
        printframe(frames,fc);
        printf("\n");
    }

    printf("\nTotal hit = %d and fault = %d",hit,fault);
}

int main()
{
    int pages[mf],fc,i,n;

    printf("\nEnter number of page references (1-%d) : ",mp);
    scanf("%d", &n);

    if(n<1 || n>mp)
    {
        printf("\nInvalid Page References !!!");
        return 0;
    }

    printf("\nEnter %d page number seperated by space : ",n);

    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("\nEnter number of frames (1-%d) : ",mf);
    scanf("%d", &fc);

    if(fc<1 || fc>mf)
    {
        printf("\nInvalid Frame Number!!!");
        return 0;
    }

    runOptimal(pages,n,fc);

    return 0;
}