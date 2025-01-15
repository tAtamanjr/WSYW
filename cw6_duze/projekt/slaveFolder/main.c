#include "main.h"


static void selectMovement(signed char *x, signed char *y, char *direction) {
  if (strcmp(direction, "w") == 0) {
    *x = 0;
    *y = -1;
  } else if (strcmp(direction, "d")) {
    *x = 1;
    *y = 0;
  } else if (strcmp(direction, "s")) {
    *x = 0;
    *y = 1;
  } else if (strcmp(direction, "a")) {
    *x = -1;
    *y = 0;
  } else if (strcmp(direction, "e")) {
    *x = 1;
    *y = -1;
  } else if (strcmp(direction, "c")) {
    *x = 1;
    *y = 1;
  } else if (strcmp(direction, "z")) {
    *x = -1;
    *y = 1;
  } else if (strcmp(direction, "q")) {
    *x = -1;
    *y = -1;
  } else {
    *x = 100;
    *y = 100;
  }
  
}


int main() {
  struct World world = toBeBorn();
  struct SpaceShip spaceShip = newSpaceShip(&world);
  spaceShip.appear(&spaceShip);

  char direction;
  signed char x, y;

  while (strcmp(direction, "N") != 0) {
    scanf("Direction: %c", &direction);
    selectMovement(&x, &y, direction);

    spaceShip.move(&spaceShip, x, y);
  }
  
  return 0;
}
