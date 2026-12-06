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

void qreset(void)
{
  ridx = 0;
  widx = 0;
  return;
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

int map[128][128];


void printmap(void)
{
  for(int y=0;y<41;y++)
  {
    for(int x=0;x<41;x++)
    {
      if(map[y][x]!=-1)
      {
        printf("%04i ",map[y][x]);
      }
      else
      {
        printf("     ");
      }
    }
    printf("\n");
  }
}


void rotatemap(void)
{
  int map2[128][128];

  memset(map2,-1,sizeof(map2));
  
  for(int y=0;y<41;y++)
  {
    for(int x=0;x<41;x++)
    {
      map2[y][x] = map[40-x][y];
    }
  }
  memcpy(map,map2,sizeof(map2));
}

void mirrormap(void)
{
  int map2[128][128];

  memset(map2,-1,sizeof(map2));
  
  for(int y=0;y<41;y++)
  {
    for(int x=0;x<41;x++)
    {
      map2[y][x] = map[y][40-x];
    }
  }
  memcpy(map,map2,sizeof(map2));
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
  memset(map,-1,sizeof(map));
  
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
    int dy=0;
    int dx=1;
    int y=0;
    int x=0;

    map[y][x] = corners[0];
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
      y+=dy;
      x+=dx;
      map[y][x]=now;
      if(now==corners[1] || now==corners[2] || now==corners[3])
      {
        //0,1
        //1,0
        //0,-1
        //-1,0
        if(dx==1)
        {
          dy=1;
          dx=0;
        }
        else if(dy==1)
        {
          dx=-1;
          dy=0;
        }
        else if(dx==-1)
        {
          dy=-1;
          dx=0;
        }
      }
      
    } while(now!=corners[0]);

    slen = (cnt/4)+1;
    printf("Side was %i long\n",slen);
  }

  printf("Corners %i %i %i %i\n",side[0],side[40],side[80],side[120]);
  printf("Middle of side is %i and %i\n",side[slen/2],side[(slen/2)+80]);

  for(int si=1;si<40;si++)
  {
    int start = side[si];
    int goal = side[120-si];
    int explored[2048];
    int parent[2048];
    int v;
    int i;
    int y=39;
    int cnt;

    printf("Si: %i start %i goal %i\n",si,start,goal);
    memset(explored,0,sizeof(explored));
    memset(parent,-1,sizeof(explored));

    qreset();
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
    cnt = 1;
    while(parent[i]!=start)
    {
      if(y>0)
      {
        map[y--][si] = parent[i];
      }
      cnt++;
      i = parent[i];
    }
    printf("Length from %i to %i was %i\n",start,goal,cnt);
  }

  printmap();

  {
    int ys[4];
    int xs[4];
    int yof;
    int xof;

    //The light with ID 1 goes at coordinates 47,30. 
    //The light with ID 2 goes at coordinates 29,59.
    //The light with ID 3 goes at coordinates 56,35.
    int ycs[3] = {30,59,35};
    int xcs[3] = {47,29,56};
    
    for(int mc=0;mc<2;mc++)
    {
      for(int ro=0;ro<4;ro++)
      {
        printf("For rotation %i\n",ro+1);
        for(int y=0;y<128;y++)
        {
          for(int x=0;x<128;x++)
          {
            if(map[y][x]>0 && map[y][x]<4)
            {
              ys[map[y][x]-1] = y;
              xs[map[y][x]-1] = x;
            }
            else if(map[y][x]==2026)
            {
              ys[3]=y;
              xs[3]=x;
            }
          }
        }
        //Correct?
        yof = ycs[0]-ys[0];
        xof = xcs[0]-xs[0];

        printf("One at: %i,%i offset %i,%i\n",ys[0],xs[0],yof,xof);
        printf("Two at: %i,%i (correct %i,%i) map: %i\n",ycs[1]-yof,xcs[1]-xof,ycs[1],xcs[1],map[ycs[1]-yof][xcs[1]-xof]);
        printf("Three at: %i,%i (correct %i,%i) map: %i\n",ycs[2]-yof,xcs[2]-xof,ycs[2],xcs[2],map[ycs[2]-yof][xcs[2]-xof]);

        if(map[ycs[1]-yof][xcs[1]-xof]==2 && map[ycs[2]-yof][xcs[2]-xof]==3)
        {
          printf("2026 at %i,%i map: %i\n",xs[3]+xof,ys[3]+yof,map[ys[3]][xs[3]]); // Enda stället med x,y?
          return 0;
        }
        rotatemap();
      }
      mirrormap();
    }
  }
  
  
  return 0;
}


#if 0
4--9--2
|  |  |
1--6--5
|  |  |
3--8--7


1 (0,1)
2 (2,0)
3 (0,2)
7 (2,2)

1 at 11,20
2 at 10,22
3 at 12,20

7 at 12,22


The light with ID 1 goes at coordinates 47,30. 
The light with ID 2 goes at coordinates 29,59.
The light with ID 3 goes at coordinates 56,35.

My positions
1 at (4,13)
2 at (33,31)
3 at (9,4)

2026 at (24,28)

#endif
