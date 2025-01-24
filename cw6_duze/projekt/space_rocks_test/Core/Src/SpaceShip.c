#include "SpaceShip.h"

static void appear(struct SpaceShip *self);
static void move(struct SpaceShip *self, int moveX, int moveY);

SpaceShip newSpaceShip(Asteroid *asteroids) {
	return (SpaceShip) {
		.posX = START_POSITION_X,
		.posY = START_POSITION_Y,
		.asteroids = asteroids,
		.appear = appear,
		.move = move
	};
}

static void appear(SpaceShip *self) {
	ST7789_DrawImage(self->posX, self->posY, SHIP_WIDTH, SHIP_HEIGHT, image_data_ship);
}

static void move(SpaceShip *self, int moveX, int moveY) {
	int actualMoveX, actualMoveY;
	uint8_t clear = 1;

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

	if (actualMoveX == 0 && actualMoveY == 0) {
		for (int y = 0; y < SHIP_HEIGHT; y++) {
				for (int x = 0; x < SHIP_WIDTH; x++) {
					if (image_data_ship[y * SHIP_WIDTH + x] != (uint16_t) 0xffff) {
						if (clear) {
							for (int i = 0; i < 6; i++) {
								if ((self->posX + (uint16_t) x > self->asteroids[i].posX) &&
									(self->posX + (uint16_t) x < self->asteroids[i].posX + ASTEROID_WIDTH) &&
									(self->posY + (uint16_t) y > self->asteroids[i].posY) &&
									(self->posY + (uint16_t) y < self->asteroids[i].posY + ASTEROID_HEIGHT)) {
									if (self->asteroids[i].body[
										(self->posX + (uint16_t) x - self->asteroids[i].posX) +
										(self->posX + (uint16_t) x - self->asteroids[i].posX) * ASTEROID_WIDTH] != 0xffff) {
										clear = 0;
										playSound(100,500);
										state = 0;
										break;
									}
								}
							}
						}
					}
					ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, image_data_ship[y * SHIP_WIDTH + x]);
				}
			}
		return;
	}

	for (int y = 0; y < SHIP_HEIGHT; y++) {
		for (int x = 0; x < SHIP_WIDTH; x++) {
			if (image_data_ship[y * SHIP_WIDTH + x] != 0xffff) ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, 0xffff);
		}
	}

	self->posX += actualMoveX;
	self->posY += actualMoveY;

	for (int y = 0; y < SHIP_HEIGHT; y++) {
		for (int x = 0; x < SHIP_WIDTH; x++) {
			if (image_data_ship[y * SHIP_WIDTH + x] != (uint16_t) 0xffff) {
				if (clear) {
					for (int i = 0; i < 6; i++) {
						if ((self->posX + (uint16_t) x > self->asteroids[i].posX) &&
							(self->posX + (uint16_t) x < self->asteroids[i].posX + ASTEROID_WIDTH) &&
							(self->posY + (uint16_t) y > self->asteroids[i].posY) &&
							(self->posY + (uint16_t) y < self->asteroids[i].posY + ASTEROID_HEIGHT)) {
							clear = 0;
							playSound(100,500);
							state = 0;
							break;
						}
					}
				}
			}
			ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, image_data_ship[y * SHIP_WIDTH + x]);
		}
	}
}
