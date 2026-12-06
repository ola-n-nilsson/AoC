#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

const int data[] = {
#include "data.txt"
};

char grid[2048][2048];
int neig[2048];

int q[2048];
int ridx=0;
int widx=0;

void queue(int n)
{
  if((widx+1)%2048==ridx)
  {
    printf("Queue full!\n");
    exit(-1);
  }
  
  q[widx]=n;
  widx = (widx+1)%2048;
}

int qempty(void)
{
  return ridx==widx;
}

int dequeue(void)
{
  int ret;
  
  if(ridx==widx)
  {
    printf("Reading empty queue!\n");
    exit(-1);
  }
  ret = q[ridx];
  ridx = (ridx+1)%2048;
  return ret;
}


int main(int argc, char* argv[])
{
  int i = 0;
  int corners[4];
  int cidx = 0;
  int side[2048];
  int sidx=0;
  int slen;
  
  memset(grid,0,sizeof(grid));
  
  while(i<(sizeof(data)/sizeof(data[0])))
  {
    int from = data[i++];

    while(data[i]>=0)
    {
      int to = data[i];

      printf("%i connected to %i\n",from,to);
      grid[from][to]=1;
      grid[to][from]=1;
      i++;
    }
    i++;
  }

  for(i=0;i<2048;i++)
  {
    int cnt = 0;

    for(int j=0;j<2048;j++)
    {
      if(grid[i][j])
      {
        cnt++;
      }
    }
    neig[i]=cnt;
    if(cnt==2)
    {
      corners[cidx++]=i;
    }
  }

  printf("Corners: %i,%i,%i,%i (%i)\n",corners[0],corners[1],corners[2],corners[3],cidx);

  {
    int cnt = 1;
    int from = corners[0];
    int now = corners[0];
    
    side[sidx++]=corners[0];
    
    //    while(!(now==corners[1] || now==corners[2] || now==corners[3]))
    do
    {
      for(i=0;i<2048;i++)
      {
        if((neig[i]==2 || neig[i]==3) && grid[i][now] && (i!=from))
        {
          printf("From %i to %i\n",now,i);
          side[sidx++]=i;      
          break;
        }
      }
      from = now;
      now = i;
      if(now!=corners[0])
      {
        cnt++;
      }
    } while(now!=corners[0]);

    slen = (cnt/4)+1;
    printf("Side was %i long\n",slen);
  }

  printf("Corners %i %i %i %i\n",side[0],side[40],side[80],side[120]);
  printf("Middle of side is %i and %i\n",side[slen/2],side[(slen/2)+80]);
  
  {
    int start = side[slen/2];
    int goal = side[(slen/2)+80];
    int explored[2048];
    int parent[2048];
    int v;
    int i;
    
    memset(explored,0,sizeof(explored));
    memset(parent,-1,sizeof(explored));

    explored[start] = 1;
    queue(start);
    while(!qempty())
    {
      v = dequeue();
      if(v==goal)
      {
        break;
      }
      for(int w=0;w<2048;w++)
      {
        if(!explored[w] && grid[v][w])
        {
          explored[w]=1;
          parent[w]=v;
          queue(w);
        }
      }
    }
    i = goal;
    while(parent[i]!=start)
    {
      printf("Backtrace from %i to %i\n",i,parent[i]);
      i = parent[i];
    }
    printf("Last back: %i\n",parent[i]);
  }
  
  return 0;
}
