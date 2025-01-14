#include "main.h"


int main() {
  struct World world = toBeBorn();
  struct SpaceShip spaceShip = newSpaceShip(&world);
  spaceShip.appear(&spaceShip);

  spaceShip.move(&spaceShip, 0, -1);
  sleep(1);

  spaceShip.move(&spaceShip, -1, 0);
  sleep(1);

  spaceShip.move(&spaceShip, -1, -1);
  sleep(1);

  spaceShip.move(&spaceShip, 0, 1);
  sleep(1);

  spaceShip.move(&spaceShip, 1, 0);
  sleep(1);
  
  spaceShip.move(&spaceShip, 1, 1);

  return 0;
}
