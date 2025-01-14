#include <stdio.h>


#include "World.h"


#define SPACE_SHIP_X_SIZE 10
#define SPACE_SHIP_Y_SIZE 10
#define WORLD_X_SIZE 60
#define WORLD_Y_SIZE 80

typedef struct SpaceShip {
  World *world;
  signed char posX;
  signed char posY;
  signed char body[SPACE_SHIP_Y_SIZE][SPACE_SHIP_X_SIZE];

  void (*appear) (struct SpaceShip *self);
  void (*move) (struct SpaceShip *self, signed char x, signed char y);
} SpaceShip;


SpaceShip newSpaceShip(World *world);