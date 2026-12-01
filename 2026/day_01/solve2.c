#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

const int data[] = {
#include "data.txt"
};

typedef struct cnt_t {
  int idx;
  int cnt;
}cnt_t;

cnt_t cnt[1001];


int comp(const void * elem1, const void * elem2) 
{
    cnt_t* f = ((cnt_t*)elem1);
    cnt_t* s = ((cnt_t*)elem2);
    if (f->cnt > s->cnt) return  1;
    if (f->cnt < s->cnt) return -1;
    return 0;
}

int main(int argc, char* argv[])
{
  for(int i=0;i<1001;i++)
  {
    cnt[i].idx = i;
  }
  
  for(int i=0;i<(sizeof(data)/sizeof(data[0]));i++)
  {
    cnt[data[i]].cnt++;
  }

  qsort (cnt, sizeof(cnt)/sizeof(*cnt), sizeof(*cnt), comp);

  for(int i=0;i<1001;i++)
  {
    if(cnt[i].cnt)
    {
      printf("%i %i\n",cnt[i+0].idx,cnt[i+0].cnt);
      printf("%i %i\n",cnt[i+1].idx,cnt[i+1].cnt);
      printf("%i %i\n",cnt[i+2].idx,cnt[i+2].cnt);
      printf("%lu\n",(unsigned long)cnt[i].idx*cnt[i+1].idx*cnt[i+2].idx);
      return 0;
    }
  }
  return 0;
}
