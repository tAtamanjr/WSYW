#include "asteroid.h"

static void move(struct Asteroid *self);

Asteroid newAsteroid(uint16_t posX) {
	return (Asteroid) {
		.posX = posX,
		.posY = -ASTEROID_HEIGHT,
		.speed = (uint16_t)getRNG(10, 30),
		.body = asteroids_array[getRNG(0,2)],
		.move = move
	};
}

static void move(struct Asteroid *self) {
	for (int y = 0; y < ASTEROID_HEIGHT; y++) {
		for (int x = 0; x < ASTEROID_WIDTH; x++) {
			if (self->body[y * ASTEROID_WIDTH + x] != 0xffff) ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, 0xffff);
		}
	}

	self->posY += self->speed;

	if (self->posY >= ST7789_HEIGHT) {
		ST7789_Fill(self->posX, (uint16_t) self->posY, self->posX + ASTEROID_WIDTH, (uint16_t) (self->posY + ASTEROID_HEIGHT), BLACK);
		self->posY = -ASTEROID_HEIGHT;

		self->posX = (uint16_t)getRNG(0, ST7789_WIDTH);
		self->body = asteroids_array[getRNG(0,2)];
		self->speed = (uint16_t)getRNG(10, 35);

		return;
	}

	for (int y = 0; y < ASTEROID_HEIGHT; y++) {
		for (int x = 0; x < ASTEROID_WIDTH; x++) {
			if (self->body[y * ASTEROID_WIDTH + x] != (uint16_t) 0xffff) ST7789_DrawPixel((uint16_t) x + self->posX, (uint16_t) y + self->posY, self->body[y * ASTEROID_WIDTH + x]);
		}
	}
}
