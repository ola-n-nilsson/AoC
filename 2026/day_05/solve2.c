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

int execute(int screen, int opidx)
{
  char buf[100];
  int ret = screen;
  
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
      sprintf(buf,"%o",screen);
      sscanf(buf,"%u",&screen);
      break;
    case 'c':
      {
        char* p = buf;
        
        sprintf(buf,"%u",screen);
        while(*p)
        {
          if(*p==('0'+data[opidx].n1))
          {
            *p='0'+data[opidx].n2;
          }
          p++;
        }
        sscanf(buf,"%u",&screen);
      }
      break;
    default:
      printf("Missing operation %c\n",data[opidx].op);
      exit(-1);
      break;
  }
  if(screen>9999)
  {
    return ret;
  }
  return screen;
}


// [9] [*9] [/2] [1->9] [oct] [bksp]
// [9] [bksp] [*9] [/2] [*5] [oct] [1->9] [0->2] [3]
char reach[10000][10000];

int main(int argc, char* argv[])
{
  int sum = 0;
  int moved = 0;
  int cm = 0;
  
  memset(reach,0,sizeof(reach));

  for(int i=0;i<10000;i++)
  {
    for(int j=0;j<(sizeof(data)/sizeof(data[0]));j++)
    {
      int nval = execute(i,j);
      printf("%i can reach %i\n",i,nval);
      reach[i][nval] = 1;
    }
  }

  // Compact down towards 0.
  do
  {
    moved=0;
    printf("Compacting %i\n",++cm);
    for(int i=1;i<10000;i++)
    {
      if(reach[0][i])
      {
        for(int j=1;j<10000;j++)
        {
          if(reach[i][j])
          {
            printf("As %i can reach %i we say 0 also can\n",i,j);
            reach[0][j]=1;
            reach[i][j]=0;
            moved++;
          }
        }
      }
    }
  } while (moved);
  
  for(int i=0;i<10000;i++)
  {
    if(reach[0][i])
    {
      printf("%i\n",i);
      sum+=i;
    }
  }
  printf("Sum: %u\n",sum);
  return 0;
}



