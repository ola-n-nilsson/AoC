#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

char* data[] = {
#include "data.txt"
};

int maxx;
int maxy;


int cntsqr(int y,int x)
{
  int y2=y+1;
  int x2=x+1;
  int sqr = 0;
  
  while((y2<maxy) && (x2<maxx))
  {
    if(data[y2][x]=='#' &&
       data[y2][x2]=='#' &&
       data[y][x2]=='#')
    {
      sqr++;
    }
    y2++;
    x2++;
  }
  return sqr;
}

int main(int argc, char* argv[])
{
  int squares = 0;

  maxx = strlen(data[0]);
  maxy = sizeof(data)/sizeof(data[0]);
  
  printf("Max %i:%i\n",maxy,maxx);

  for(int y=0;y<maxy;y++)
  {
    for(int x=0;x<maxx;x++)
    {
      if(data[y][x]=='#')
      {
        squares += cntsqr(y,x);
      }
    }
  }

  printf("Squares: %i\n",squares);
  
  return 0;
}
