#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#if 1
char *seed = "pwbtjcvn";
int pstart = 1344;
int plength = 16;
#else
char *seed = "abcde";
int pstart = 60;
int plength = 8;
#endif

char seq[1024*1024*4];
  
int main(int argc, char* argv[])
{
  int j = strlen(seed);

  memset(seq,0,sizeof(seq));
  strcpy(seq,seed);
  
  for(int i=1;j<(pstart+plength);i++)
  {
    //printf("Copying %i chars (j at %i length %i)\n",i,j,pstart+plength);
    for(int ii=0;ii<i;ii++)
    {
      seq[j+i-ii-1] = seq[i+ii-1];
    }
    j+=i;
    printf("Seq: %s\n",seq);
  }
  seq[pstart+plength-1] = '\0';
  printf("Passwd: %s\n",&seq[pstart-1]);
  return 0;
}
