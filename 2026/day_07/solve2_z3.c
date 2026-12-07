#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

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

char* names[] = {
#include "data_namess.txt"
};

typedef struct pos_t {
  int known;
  int y;
  int x;
} pos_t;

pos_t positions[END+1];


int main(int argc, char* argv[])
{
  int i=0;
  int changed = 0;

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
  } while(changed);

  // Generate a equation system for Z3 for the rest
  /*
    from z3 import *

    # 1. Define variables
    a = Real('a')
  */
  printf("from z3 import *\n\n# 1. Define variables\n");
  for(i=1;i<END;i++)
  {
    if(!positions[i].known)
    {
      printf("%sX = Real('%sX')\n",names[i],names[i]);
      printf("%sY = Real('%sY')\n",names[i],names[i]);
    }
  }

  /*
    # 2. Formulate constraints (equations)
    solver = Solver()
  */
    
  printf("\n# 2. Formulate constraints (equations)\nsolver = Solver()\n");
  
  i=0;
  while(i<(sizeof(data)/sizeof(data[0])))
  {
    //N,BETWEEN,NNHWTD,JH,-1,
    //VCDNFS,FROM,-66,162,MSJSS,-1,
    //WSQ,AT,9718,14441,-1,

  /*
    solver.add(e+f==3)
  */
    
    switch(data[i+1])
    {
      case AT:
        //printf("eq%i = %sX == %i\n",eq++,names[data[i]],data[i+2]);
        //printf("eq%i = %sY == %i\n",eq++,names[data[i]],data[i+3]);
        i+=5;
        break;
      case BETWEEN:
        {
          // x1 = (x2+x3)/2
          int known = 0;
          char x1[20];
          char x2[20];
          char x3[20];
          char y1[20];
          char y2[20];
          char y3[20];

          if(positions[data[i]].known)
          {
            known++;
            sprintf(x1,"%i",positions[data[i]].x);
            sprintf(y1,"%i",positions[data[i]].y);
          }
          else
          {
            sprintf(x1,"%sX",names[data[i]]);
            sprintf(y1,"%sY",names[data[i]]);
          }
          if(positions[data[i+2]].known)
          {
            known++;
            sprintf(x2,"%i",positions[data[i+2]].x);
            sprintf(y2,"%i",positions[data[i+2]].y);
          }
          else
          {
            sprintf(x2,"%sX",names[data[i+2]]);
            sprintf(y2,"%sY",names[data[i+2]]);
          }
          if(positions[data[i+3]].known)
          {
            known++;
            sprintf(x3,"%i",positions[data[i+3]].x);
            sprintf(y3,"%i",positions[data[i+3]].y);
          }
          else
          {
            sprintf(x3,"%sX",names[data[i+3]]);
            sprintf(y3,"%sY",names[data[i+3]]);
          }

  /*
    solver.add(e+f==3)
  */

          if(known<3)
          {
            printf("solver.add(%s == (%s+%s)/2)\n",x1,x2,x3);
            printf("solver.add(%s == (%s+%s)/2)\n",y1,y2,y3);
          }
        }
        i+=5;
        break;
      case FROM:
        {
          int known = 0;
          char x1[20];
          char x2[20];
          char y1[20];
          char y2[20];

          if(positions[data[i]].known)
          {
            known++;
            sprintf(x1,"%i",positions[data[i]].x);
            sprintf(y1,"%i",positions[data[i]].y);
          }
          else
          {
            sprintf(x1,"%sX",names[data[i]]);
            sprintf(y1,"%sY",names[data[i]]);
          }
          if(positions[data[i+4]].known)
          {
            known++;
            sprintf(x2,"%i",positions[data[i+4]].x);
            sprintf(y2,"%i",positions[data[i+4]].y);
          }
          else
          {
            sprintf(x2,"%sX",names[data[i+4]]);
            sprintf(y2,"%sY",names[data[i+4]]);
          }

          if(known<2)
          {
            printf("solver.add(%s == %i + %s)\n",x1,data[i+2],x2);
            printf("solver.add(%s == %i + %s)\n",y1,data[i+3],y2);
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

  /*
    # 3. Check satisfiability & 4. Get solution
    if solver.check() == sat:
      model = solver.model()
      print("Solution found:")
      print(f"a = {model[a]}, b = {model[b]}, c = {model[c]}, d = {model[d]}, e = {model[e]}, f = {model[f]}") # Output: x=6, y=4
    else:
      print("No solution found.")

   */
  printf("# 3. Check satisfiability & 4. Get solution\n");
  printf("if solver.check() == sat:\n");
  printf("\tmodel = solver.model()\n");
  printf("\tprint(\"Solution found:\")\n");
  printf("\tprint(f\"XX = {model[XX]}, XY = {model[XY]}\")\n");
  printf("else:\n");
  printf("\tprint(\"No solution found.\")\n");
  return 0;
}

