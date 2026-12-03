#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

char* data[] = {
#include "data.txt"
};

int maxx;
int maxy;

int cntsqr(int y,int x)
{
  int sqr = 0;

  // 1,-1
  // -1,-1
  // 0,-2

  for(int dyx=1;dyx<maxy;dyx++)
  {
    int dd=1;

    // No rotation
    if(((y+dyx)<maxy) &&
       ((x+dyx)<maxx) &&
       data[y+dyx][x]=='#' &&
       data[y][x+dyx]=='#' &&
       data[y+dyx][x+dyx]=='#')
    {
      sqr++;
    }

    // Rotate, remember to check that we are on the map and that all Ys are more than current y
    while(dd<dyx)
    {
      if(((y+dyx-dd)<maxy) && ((x-dd)>=0) && ((y+dd)<maxy) && ((x+dyx-dd)<maxx) && ((y+dyx)<maxy) && ((x+dyx-(dd*2))>=0) && ((x+dyx-(dd*2))<maxx))
      {
        if(data[y+dyx-dd][x-dd]=='#' &&  //Lower left
           data[y+dd][x+dyx-dd]=='#' &&  // Upper right
           data[y+dyx][x+dyx-(dd*2)]=='#') // Lower right
        {
          sqr++;
        }
      } 
      dd++;
    }
  }
  
  return sqr;
}

int main(int argc, char* argv[])
{
  int squares = 0;

  maxx = strlen(data[0]);
  maxy = sizeof(data)/sizeof(data[0]);
  
  printf("Max %i:%i\n",maxy,maxx);

  for(int y=0;y<maxy;y++)
  {
    for(int x=0;x<maxx;x++)
    {
      if(data[y][x]=='#')
      {
        squares += cntsqr(y,x);
      }
    }
  }

  printf("Squares: %i\n",squares);
  
  return 0;
}

#if 0

.............
.............
.............
....#...#.... 3,4  3,8
.............
.............
.............
....#...#.... 7,4  7,8
.............
.............
.............


.............
.............
.............
....#........ 3,4 
.......#..... 4,7 (1,-1)  Upper right
.............
...#......... 6,3 (-1,-1) lower left
......#...... 7,6 (0,-2)
.............
.............
.............

.............
.............
.............
....#........ 3,4
.............
..#...#.....  5,2  5,6  (-2,-2) (2,-2)
.............
....#........ 7,4 (0,-4)
.............
.............
.............

3,4  
3,8 (3,-3) = 6,5
7,4 (-3,-3) = 4,1
7,8 (0,-6) = 7,2

............
.............
.............
....#........ 3,4
.#...........
............  
.....#.......
..#.......... 
.............
.............
.............
  
#endif
