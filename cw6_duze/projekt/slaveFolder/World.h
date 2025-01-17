#include <stdio.h>


#define SPACE_SHIP_X_SIZE 10
#define SPACE_SHIP_Y_SIZE 10
#define WORLD_X_SIZE 60
#define WORLD_Y_SIZE 80


typedef struct World {
  signed char everything[WORLD_Y_SIZE][WORLD_X_SIZE];

  void (*drawWorld) (struct World *self);
} World;


World toBeBorn();
