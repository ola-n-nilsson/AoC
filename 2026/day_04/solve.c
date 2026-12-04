#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

char* data[] = {
#include "data.txt"
};

int seqlen(char* seq)
{
  int slen = 1;
  int len = strlen(seq);
  int solved = 0;
  char modseq[100];
  
  do
  {
    int i;
    strcpy(modseq,seq);
    
    for(i=slen;i<len;i++)
    {
      if(modseq[i]=='?')
      {
        continue; //This could be whatever.
      }
      if(modseq[i] == modseq[i%slen])
      {
        continue; //This is according to sequence.
      }
      if(modseq[i%slen] == '?')
      {
        modseq[i%slen] = modseq[i];
        continue; //Now this is according to sequence.
      }
      break; //Not a correct slen.
    }
    if(i==len)
    {
      solved = 1;
    }
    else
    {
      slen++;
    }
  } while(!solved && (slen<len));

  printf("Ola: for %s len is %i\n",seq,slen);
  
  return slen;
}

int main(int argc, char* argv[])
{
  int sum = 0;
  
  for(int i=0;i<(sizeof(data)/sizeof(data[0]));i++)
  {
    sum += seqlen(data[i]);
  }

  printf("Sum: %i\n",sum);
  
  return 0;
}
