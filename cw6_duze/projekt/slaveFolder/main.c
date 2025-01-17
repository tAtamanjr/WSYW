#include "main.h"


static void selectMovement(signed char *x, signed char *y, char direction);


int main() {
  struct World world = toBeBorn();
  struct SpaceShip spaceShip = newSpaceShip(&world);
  spaceShip.appear(&spaceShip);

  char direction = ' ';
  signed char x, y;

  while (strcmp(&direction, "N") != 0) {
    scanf("%s", &direction);
    getchar();
    selectMovement(&x, &y, direction);

    spaceShip.move(&spaceShip, x, y);
  }
  
  return 0;
}

static void selectMovement(signed char *x, signed char *y, char direction) {
  if (strcmp(&direction, "w") == 1) {
    *x = 0;
    *y = -1;
    return;
  }
  if (strcmp(&direction, "d") == 1) {
    *x = 1;
    *y = 0;
    return;
  }
  if (strcmp(&direction, "s") == 1) {
    *x = 0;
    *y = 1;
    return;
  }
  if (strcmp(&direction, "a") == 1) {
    *x = -1;
    *y = 0;
    return;
  }
  if (strcmp(&direction, "e") == 1) {
    *x = 1;
    *y = -1;
    return;
  }
  if (strcmp(&direction, "c") == 1) {
    *x = 1;
    *y = 1;
    return;
  }
  if (strcmp(&direction, "z") == 1) {
    *x = -1;
    *y = 1;
    return;
  }
  if (strcmp(&direction, "q") == 1) {
    *x = -1;
    *y = -1;
    return;
  }
  *x = 0;
  *y = 0;
}