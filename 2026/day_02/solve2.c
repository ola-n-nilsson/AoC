#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

char* data = 
#include "data.txt"
;

int cnt[256];

char* way = "roygbvroygbv";

int dist(char a, char b)
{
  char* p = way;
  char* t;

  while(*p!=a)
  {
    p++;
  }
  t=p+1;
  while(*t!=b)
  {
    t++;
  }
  return t-p;
}

char* longest(char a)
{
  char* p = way;

  while(*p!=a)
  {
    p++;
  }
  p++;
  while(*p!=a)
  {
    p++;
  }
  return p;
}

int main(int argc, char* argv[])
{
  unsigned long steps = 0;
  int len = strlen(data);
  char at = 'r';

  memset(cnt,0,sizeof(cnt));
  for(int i=0;i<len;i++)
  {
    cnt[data[i]]++;
  }

  printf("Took: ");
  
  while(len)
  {
    char* l = longest(at);

    while(!cnt[*l])
    {
      l--;
    }
    len--;
    cnt[*l]--;
    printf("%c",*l);
    steps += dist(at,*l);
    at = *l;
  }

  printf("\nSteps: %lu\n",steps);
  return 0;
}
