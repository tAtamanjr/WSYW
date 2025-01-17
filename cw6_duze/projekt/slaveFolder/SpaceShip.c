#include "SpaceShip.h"


static void appear(struct SpaceShip *self);
static void move(struct SpaceShip *self, signed char moveX, signed char moveY);


SpaceShip newSpaceShip(struct World *world) {
  return (SpaceShip) {
    .world = world,
    .posX = WORLD_X_SIZE / 2 - SPACE_SHIP_X_SIZE / 2,
    .posY = WORLD_Y_SIZE / 2 - SPACE_SHIP_Y_SIZE / 2,
    .body = {
      {0, 1, 0, 0, 1, 1, 0, 0, 1, 0},
      {1, 1, 0, 0, 1, 1, 0, 0, 1, 1},
      {1, 0, 0, 0, 1, 1, 0, 0, 0, 1},
      {1, 0, 0, 1, 1, 1, 1, 0, 0, 1},
      {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
      {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
      {1, 0, 0, 1, 1, 1, 1, 0, 0, 1},
      {1, 0, 0, 0, 1, 1, 0, 0, 0, 1},
      {1, 0, 0, 1, 1, 1, 1, 0, 0, 1},
      {1, 0, 1, 1, 0, 0, 1, 1, 0, 1}},
    .appear = appear,
    .move = move};
}

static void appear(SpaceShip *self) {
  for (int y = 0; y < SPACE_SHIP_Y_SIZE; y++) {
    for (int x = 0; x < SPACE_SHIP_X_SIZE; x++) {
      if (self->body[y][x] == 1) {
        self->world->everything[self->posY + y][self->posX + x] = 1;
      }
    }
  }
  self->world->drawWorld(self->world);
}

static void move(SpaceShip *self, signed char moveX, signed char moveY) {
  int counter = 0;

  if (
    (moveX == 0 & moveY == 0) |
    (self->posX + moveX < 0) |
    (self->posX + moveX > (WORLD_X_SIZE - SPACE_SHIP_X_SIZE)) |
    (self->posY + moveY < 0) |
    (self->posY + moveY > (WORLD_Y_SIZE - SPACE_SHIP_Y_SIZE))
  ) {
    return;
  }

  int xStart, xInc;
  int yStart, yInc;

  xStart = 0;
  xInc = 1;

  yStart = 0;
  yInc = 1;

  for (int y = 0; y < SPACE_SHIP_Y_SIZE; y++) {
    for (int x = 0; x < SPACE_SHIP_X_SIZE; x++) {
      if (self->body[y][x] == 1) {
        self->world->everything[self->posY + y][self->posX + x] = 0;
        counter++;
      }
    }
  }

  self->posX += moveX;
  self->posY += moveY;

  for (int y = 0; y < SPACE_SHIP_Y_SIZE; y++) {
    for (int x = 0; x < SPACE_SHIP_X_SIZE; x++) {
      if (self->body[y][x] == 1) {
        self->world->everything[self->posY + y][self->posX + x] = 1;
        counter++;
      }
    }
  }

  self->world->drawWorld(self->world);
}