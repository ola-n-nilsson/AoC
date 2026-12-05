#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

typedef struct inst_t {
  char op;
  int n1;
  int n2;
} inst_t;

inst_t data[] = {
#include "data.txt"
};

unsigned long execute(unsigned long screen, int opidx)
{
  char buf[100];

  switch(data[opidx].op)
  {
    case '+':
      screen*=10;
      screen+=data[opidx].n1;
      break;
    case 'b':
      screen/=10;
      break;
    case '*':
      screen*=data[opidx].n1;
      break;
    case '/':
      screen/=data[opidx].n1;
      break;
    case 'o':
      sprintf(buf,"%lo",screen);
      sscanf(buf,"%lu",&screen);
      break;
    case 'c':
      {
        char* p = buf;
        
        sprintf(buf,"%lu",screen);
        while(*p)
        {
          if(*p==('0'+data[opidx].n1))
          {
            *p='0'+data[opidx].n2;
          }
          p++;
        }
        sscanf(buf,"%lu",&screen);
      }
      break;
    default:
      printf("Missing operation %c\n",data[opidx].op);
      exit(-1);
      break;
  }
  return screen;
}

typedef struct cache_t
{
  unsigned long val;
  int depth;
} cache_t;

cache_t cache[10000];
int cidx = 0;

int findinc(unsigned long screen,int depth)
{
  for(int i=0;i<cidx;i++)
  {
    if((cache[i].val==screen) && (cache[i].depth==depth))
    {
      return i;
    }
  }
  return -1;
}

void rec(unsigned long screen, int depth)
{
  int fc = findinc(screen,depth);

  if(fc>=0 || depth>3)
  {
    return;
  }
  cache[cidx].val = screen;
  cache[cidx].depth = depth;
  cidx++;

  for(int i=0;i<(sizeof(data)/sizeof(data[0]));i++)
  {
    unsigned long nval = execute(screen,i);
    rec(nval,depth+1);
  }

  return;
}

// [9] [*9] [/2] [1->9] [oct] [bksp]
// [9] [bksp] [*9] [/2] [*5] [oct] [1->9] [0->2] [3]

int main(int argc, char* argv[])
{
  unsigned long used[10000];
  unsigned long sum = 0;
  
  memset(cache,-1,sizeof(cache));
  memset(used,0,sizeof(used));

  rec(0,0);
  for(int i=0;i<cidx;i++)
  {
    //    printf("%lu (%i)\n",cache[i].val,cache[i].depth);
    if(!used[cache[i].val])
    {
      used[cache[i].val] = 1;
      //printf("%lu\n",cache[i].val);
      sum+=cache[i].val;
    }
  }
  for(int i=0;i<10000;i++)
  {
    if(used[i])
    {
      printf("%i\n",i);
    }
  }
  printf("Sum: %lu\n",sum);
  return 0;
}

