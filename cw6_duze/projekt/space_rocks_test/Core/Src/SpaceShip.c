#include "SpaceShip.h"

static void appear(struct SpaceShip *self);
static void move(struct SpaceShip *self, int moveX, int moveY);

SpaceShip newSpaceShip() {
	return (SpaceShip) {
		.posX = START_POSITION_X,
		.posY = START_POSITION_Y,
		.appear = appear,
		.move = move
	};
}

static void appear(SpaceShip *self) {
	ST7789_DrawImage(self->posX, self->posY, SHIP_WIDTH, SHIP_HEIGHT, image_data_ship);
}

static void move(SpaceShip *self, int moveX, int moveY) {
	int actualMoveX, actualMoveY;

	if (moveX == 0) {
		actualMoveX = 0;
	} else if (self->posX + moveX > ST7789_WIDTH - SHIP_WIDTH) {
		actualMoveX = -self->posX;
	} else if (self->posX + moveX < 0) {
		actualMoveX = ST7789_WIDTH - SHIP_WIDTH - self->posX;
	} else actualMoveX = moveX;

	if(moveY == 0) {
		actualMoveY = 0;
	} else if (self->posY + moveY > ST7789_HEIGHT - SHIP_HEIGHT) {
		actualMoveY = ST7789_HEIGHT - SHIP_HEIGHT - self->posY;
	} else if (self->posY + moveY < 0) {
		actualMoveY = -self->posY;
	} else actualMoveY = moveY;

	if (actualMoveX == 0 && actualMoveY == 0) return;

	for (int y = 0; y < SHIP_HEIGHT; y++) {
		for (int x = 0; x < SHIP_WIDTH; x++) {
			if (image_data_ship[y * SHIP_WIDTH + x] != (uint16_t) 0xffff) ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, (uint16_t) 0xffff);
		}
	}

	self->posX += actualMoveX;
	self->posY += actualMoveY;

	for (int y = 0; y < SHIP_HEIGHT; y++) {
		for (int x = 0; x < SHIP_WIDTH; x++) {
			if (image_data_ship[y * SHIP_WIDTH + x] != (uint16_t) 0xffff) ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, image_data_ship[y * SHIP_WIDTH + x]);
		}
	}
}
