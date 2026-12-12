#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#if 1
char *seed = "pwbtjcvn";
int pstart = 1344;
int plength = 16;
#else
char *seed = "abcde";
int pstart = 60;
int plength = 8;
#endif

unsigned long isqrt(unsigned long n)
{
  unsigned long x;
  
  if (n == 0) return 0;

  x = sqrt((double)n);

  // Correct possible rounding error without risking overflow
  while (x + 1 <= n / (x + 1)) ++x;  // bump up if we were low
  while (x > 0 && x > n / x) --x;    // bump down if we were high

  return x; // exact floor(sqrt(n))
}

// https://oeis.org/A128076
unsigned long getintervall(unsigned long i)
{
  // t=floor((-1+sqrt(8*n-7))/2)
  unsigned long j =(isqrt(8*(i-strlen(seed)+1)-7)-1)/2;

  return j;
}

unsigned long getsum(unsigned long i)
{
  return (((i+1)*i)/2) + strlen(seed);
}

char seq[1024*1024*4];

int main(int argc, char* argv[])
{
  unsigned long idx;
  int j = strlen(seed);

  memset(seq,0,sizeof(seq));
  strcpy(seq,seed);

  // Cowardly generating a sequence and avoid edge case.
  for(int i=1;j<(200000);i++)
  {
    for(int ii=0;ii<i;ii++)
    {
      seq[j+i-ii-1] = seq[i+ii-1];
    }
    j+=i;
  }

  printf("Password: ");
  for(int i=0;i<plength;i++) 
  {
    idx = pstart + i - 1 + 100000000000000; 
    do
    {
      unsigned long j = getintervall(idx);
      unsigned long js = getsum(j);
      unsigned long je = js+j;

      //printf("Pass[%i] is %lu in intervall %lu that starts at %lu and ends at %lu\n",i,idx,j,js,je);
      //printf("Before that came from %lu steps after %lu = %lu\n",je-idx,j,j+(je-idx));
      idx = j+(je-idx);
    } while(idx>(2*plength));
    //printf("Pass char: %c\n",seq[idx]);
    printf("%c",seq[idx]);
  }
  printf("\n");

  return 0;
}
