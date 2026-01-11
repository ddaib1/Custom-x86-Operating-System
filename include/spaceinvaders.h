#ifndef SPACEINVADERS_HEADER_GUARD
#define SPACEINVADERS_HEADER_GUARD

#include <stdint.h>

#define GAME_WIDTH 80
#define GAME_HEIGHT 23
#define MAX_BULLETS 10
#define MAX_ENEMY_BULLETS 15
#define ENEMY_ROWS 4
#define ENEMY_COLS 11
#define PLAYER_Y 21

typedef struct {
	uint8_t x;
	uint8_t y;
	uint8_t active;
} bullet_t;

typedef struct {
	uint8_t x;
	uint8_t y;
	uint8_t alive;
} enemy_t;

typedef struct {
	uint8_t x;
	bullet_t bullets[MAX_BULLETS];
	enemy_t enemies[ENEMY_ROWS * ENEMY_COLS];
	bullet_t enemy_bullets[MAX_ENEMY_BULLETS];
	uint8_t direction;
	uint8_t move_down;
	uint16_t score;
	uint8_t game_over;
	uint8_t won;
	uint16_t tick;
} game_state_t;

void cmd_spaceinvaders(void);

#endif
