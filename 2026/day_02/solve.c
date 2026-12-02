#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

char* data = 
#include "data.txt"
;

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


int main(int argc, char* argv[])
{
  unsigned long steps = 0;
  int len = strlen(data);
  char at = 'r';
  
  for(int i=0;i<len;i++)
  {
    steps += dist(at,data[i]);
    at = data[i];
  }
  printf("Steps: %lu\n",steps);
  return 0;
}
