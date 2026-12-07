#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#if 1
typedef enum names_t {
#include "data_names.txt"
} names_t;

typedef enum op_t {
  AT = 0,
  BETWEEN,
  FROM
} op_t;

const int data[] = {
#include "data.txt"
};
#else
typedef enum names_t {
#include "data_names_example.txt"
} names_t;

typedef enum op_t {
  AT = 0,
  BETWEEN,
  FROM
} op_t;

const int data[] = {
#include "data_example.txt"
};
#endif

typedef struct pos_t {
  int known;
  int y;
  int x;
} pos_t;

pos_t positions[END+1];

int main(int argc, char* argv[])
{
  int changed = 0;
  int turn = 1;
  int i=0;
  memset(positions,0,sizeof(positions));

  do
  {
    changed = 0;
    i=0;
    while(i<(sizeof(data)/sizeof(data[0])))
    {
      //N,BETWEEN,NNHWTD,JH,-1,
      //VCDNFS,FROM,-66,162,MSJSS,-1,
      //WSQ,AT,9718,14441,-1,

      switch(data[i+1])
      {
        case AT:
          if(!positions[data[i]].known)
          {
            positions[data[i]].known = 1;
            positions[data[i]].y = data[i+3];
            positions[data[i]].x = data[i+2];
            changed++;
          }
          i+=5;
          break;
        case BETWEEN:
          if(!positions[data[i]].known)
          {
            if(positions[data[i+2]].known && positions[data[i+3]].known)
            {
              positions[data[i]].known = 1;
              positions[data[i]].y = (positions[data[i+2]].y + positions[data[i+3]].y)/2;
              positions[data[i]].x = (positions[data[i+2]].x + positions[data[i+3]].x)/2;
              changed++;
            }
          }
          i+=5;
          break;
        case FROM:
          if(!positions[data[i]].known)
          {
            if(positions[data[i+4]].known)
            {
              positions[data[i]].known = 1;
              positions[data[i]].y = positions[data[i+4]].y + data[i+3];
              positions[data[i]].x = positions[data[i+4]].x + data[i+2];
              changed++;
            }
          }
          i+=6;
          break;
        default:
          printf("Unknown OP\n");
          exit(-1);
          break;
      }
    }
    printf("Turn %i changed %i\n",turn++,changed);
  } while(changed);

  if(positions[SHOVEL].known)
  {
    printf("SHOVEL %i,%i\n",positions[SHOVEL].x,positions[SHOVEL].y);
  }
  else
  {
    printf("SHOVEL not known\n");
  }
 
  return 0;
}
