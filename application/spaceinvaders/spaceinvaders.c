#include <stdint.h>
#include "spaceinvaders.h"
#include "console.h"
#include "keyboard.h"
#include "string.h"
#include "portmap.h"

static game_state_t game;
static char screen_buffer[GAME_WIDTH * GAME_HEIGHT];

// Initializes game state
static void init_game(void)
{
	game.x = GAME_WIDTH / 2;
	game.score = 0;
	game.game_over = 0;
	game.won = 0;
	game.direction = 1;
	game.move_down = 0;
	game.tick = 0;
	    
	// Initialize player bullets
	for (int i = 0; i < MAX_BULLETS; i++) {
		game.bullets[i].active = 0;
	}
    
	// Initialize enemy bullets
	for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
		game.enemy_bullets[i].active = 0;
	}
	    
	// Initialize enemies in formation
	for (int row = 0; row < ENEMY_ROWS; row++) {
		for (int col = 0; col < ENEMY_COLS; col++) {
			int idx = row * ENEMY_COLS + col;
			game.enemies[idx].x = 10 + col * 6;
			game.enemies[idx].y = 2 + row * 2;
			game.enemies[idx].alive = 1;
		}
	}
}

// Clears screen buffer
static void clear_screen_buffer(void)
{
	memset(screen_buffer, ' ', GAME_WIDTH * GAME_HEIGHT);
}

// Draws to screen buffer
static void draw_to_buffer(uint8_t x, uint8_t y, char c)
{
	if (x < GAME_WIDTH && y < GAME_HEIGHT) {
		screen_buffer[y * GAME_WIDTH + x] = c;
	}
}

// Renders the screen buffer directly to VGA
static void render_screen(void)
{
	char* VGA_BUFFER = (char*) 0xb8000;
	uint8_t color = 0x07; // Use default VGA colors (will inherit current terminal colors)
    
	for (int y = 0; y < GAME_HEIGHT; y++) {
		for (int x = 0; x < GAME_WIDTH; x++) {
			int vga_offset = (y * 80 + x) * 2;
			VGA_BUFFER[vga_offset] = screen_buffer[y * GAME_WIDTH + x];
			// Leave color byte unchanged to preserve user's color settings
		}
	}
}

// Draws player
static void draw_player(void)
{
	draw_to_buffer(game.x - 1, PLAYER_Y, '/');
	draw_to_buffer(game.x, PLAYER_Y, 'A');
	draw_to_buffer(game.x + 1, PLAYER_Y, '\\');
}

// Draws enemies
static void draw_enemies(void)
{
	for (int i = 0; i < ENEMY_ROWS * ENEMY_COLS; i++) {
		if (game.enemies[i].alive) {
			uint8_t x = game.enemies[i].x;
			uint8_t y = game.enemies[i].y;
			draw_to_buffer(x - 1, y, '<');
			draw_to_buffer(x, y, 'O');
			draw_to_buffer(x + 1, y, '>');
		}
	}
}

// Draws bullets
static void draw_bullets(void)
{
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (game.bullets[i].active) {
			draw_to_buffer(game.bullets[i].x, game.bullets[i].y, '|');
		}
	}
	   
	for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
		if (game.enemy_bullets[i].active) {
			draw_to_buffer(game.enemy_bullets[i].x, game.enemy_bullets[i].y, '!');
		}
	}
}

// Draws HUD
static void draw_hud(void)
{
	char score_str[20];
	char* ptr = score_str;
	    
	strcpy(ptr, "Score: ");
	ptr += 7;
	    
	// Convert score to string
	uint16_t score = game.score;
	if (score == 0) {
		*ptr++ = '0';
	} else {
		char temp[6];
		int idx = 0;
		while (score > 0) {
			temp[idx++] = '0' + (score % 10);
			score /= 10;
		}
		for (int i = idx - 1; i >= 0; i--) {
			*ptr++ = temp[i];
		}
	}
	*ptr = '\0';
	    
	// Draw score at bottom
	for (int i = 0; score_str[i] != '\0' && i < GAME_WIDTH; i++) {
		draw_to_buffer(i, GAME_HEIGHT - 1, score_str[i]);
	}
}

// Fires player bullet
static void fire_bullet(void)
{
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!game.bullets[i].active) {
			game.bullets[i].x = game.x;
			game.bullets[i].y = PLAYER_Y - 1;
			game.bullets[i].active = 1;
			break;
		}
	}
}

// Fires enemy bullet
static void fire_enemy_bullet(uint8_t x, uint8_t y)
{
	for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
		if (!game.enemy_bullets[i].active) {
			game.enemy_bullets[i].x = x;
			game.enemy_bullets[i].y = y + 1;
			game.enemy_bullets[i].active = 1;
			break;
		}
	}
}

// Updates bullets
static void update_bullets(void)
{
	// Update player bullets (faster)
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (game.bullets[i].active) {
			if (game.bullets[i].y > 0) {
				game.bullets[i].y--;
			} else {
				game.bullets[i].active = 0;
			}
		}
	}
    
	// Update enemy bullets (slower)
	static uint8_t enemy_bullet_counter = 0;
	enemy_bullet_counter++;
    
	if (enemy_bullet_counter >= 2) {
		enemy_bullet_counter = 0;
		for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
			if (game.enemy_bullets[i].active) {
				if (game.enemy_bullets[i].y < GAME_HEIGHT - 2) {
					game.enemy_bullets[i].y++;
				} else {
					game.enemy_bullets[i].active = 0;
		        	}
			}
		}
	}
}

// Checks bullet collisions
static void check_collisions(void)
{
	// Check player bullets hitting enemies
	for (int i = 0; i < MAX_BULLETS; i++) {
		if (!game.bullets[i].active) continue;
        
		for (int j = 0; j < ENEMY_ROWS * ENEMY_COLS; j++) {
			if (!game.enemies[j].alive) continue;
			            
			uint8_t ex = game.enemies[j].x;
			uint8_t ey = game.enemies[j].y;
			uint8_t bx = game.bullets[i].x;
			uint8_t by = game.bullets[i].y;
            
			if (by == ey && bx >= ex - 1 && bx <= ex + 1) {
				game.enemies[j].alive = 0;
				game.bullets[i].active = 0;
				game.score += 10;
				break;
			}
 		}
	}
    
	// Check enemy bullets hitting player
	for (int i = 0; i < MAX_ENEMY_BULLETS; i++) {
		if (!game.enemy_bullets[i].active) continue;
		        
		uint8_t bx = game.enemy_bullets[i].x;
		uint8_t by = game.enemy_bullets[i].y;
		        
		if (by == PLAYER_Y && bx >= game.x - 1 && bx <= game.x + 1) {
			game.game_over = 1;
		}
	}
}

// Updates enemy positions
static void update_enemies(void)
{
	// Check if we need to move down on THIS update
	if (game.move_down) {
		// Move all enemies down
		for (int i = 0; i < ENEMY_ROWS * ENEMY_COLS; i++) {
			if (!game.enemies[i].alive) continue;
			            
			game.enemies[i].y++;
			if (game.enemies[i].y >= PLAYER_Y - 1) {
				game.game_over = 1;
			}
		}
		// Reverse direction and clear the move_down flag
		game.direction = -game.direction;
		game.move_down = 0;
	} else {
		// Move enemies horizontally
		uint8_t hit_edge = 0;
        	
		for (int i = 0; i < ENEMY_ROWS * ENEMY_COLS; i++) {
			if (!game.enemies[i].alive) continue;
			
			game.enemies[i].x += game.direction;
			            
			// Check if this enemy will hit the edge on the NEXT move
			if ((game.direction > 0 && game.enemies[i].x >= GAME_WIDTH - 4) ||
				(game.direction < 0 && game.enemies[i].x <= 3)) {
				hit_edge = 1;
			}
		}
        	
		// If we hit the edge, set flag to move down on next update
		if (hit_edge) {
			game.move_down = 1;
		}
	}
	
	// Random enemy shooting
	if (game.tick % 50 == 0) {
		for (int col = 0; col < ENEMY_COLS; col++) {
			// Find bottom-most alive enemy in column
			for (int row = ENEMY_ROWS - 1; row >= 0; row--) {
				int idx = row * ENEMY_COLS + col;
				if (game.enemies[idx].alive) {
					if ((game.tick / 50 + col) % 9 == 0) {
						fire_enemy_bullet(game.enemies[idx].x, game.enemies[idx].y);
					}
				break;
				}
			}
		}
	}
}

// Checks win condition
static void check_win(void)
{
	uint8_t any_alive = 0;
	for (int i = 0; i < ENEMY_ROWS * ENEMY_COLS; i++) {
		if (game.enemies[i].alive) {
			any_alive = 1;
			break;
		}
	}
	if (!any_alive) {
		game.won = 1;
	}
}

// Simple delay
static void delay(uint32_t count)
{
	for (volatile uint32_t i = 0; i < count; i++);
}

// Main game function
void cmd_spaceinvaders(void)
{
	clear_terminal();
	init_game();
	    
	print_string("SPACE INVADERS\n");
	print_string("Arrow keys to move, SPACE to shoot, Q to quit\n");
	print_string("Press SPACE to start...\n");
	
	// Wait for space to start
	while (1) {
		uint8_t key = scan();
		if (key && charmap[key] == ' ') {
			break;
		}
		if (key && charmap[key] == 'q') {
			clear_terminal();
			return;
		}
	}
	    
	// Clear and set up game screen (only once)
	clear_terminal();
	    
	// Main game loop
	while (!game.game_over && !game.won) {
		game.tick++;
		        
		// Handle input
		uint8_t key = scan();
		if (key) {
			char ch = charmap[key];
			if (ch == 'q') {
				break;
			} else if (ch == ' ') {
				fire_bullet();
			} else if (key == 0x4B) { // Left arrow
				if (game.x > 2) game.x--;
			} else if (key == 0x4D) { // Right arrow
				if (game.x < GAME_WIDTH - 3) game.x++;
			}
		}
	
		// Update game state
		if (game.tick % 3 == 0) {
			update_bullets();
			check_collisions();
		}
			
		if (game.tick % 35 == 0) {
			update_enemies();
		}
		
		check_win();
		
		// Render frame (directly to VGA buffer)
		clear_screen_buffer();
		
		draw_enemies();
		draw_player();
		draw_bullets();
		draw_hud();
		
		render_screen();
		
		delay(500000);
	}
    
	// Game over screen
	clear_terminal();
	if (game.won) {
		print_string("YOU WIN!\n");
	} else if (game.game_over) {
		print_string("GAME OVER!\n");
	}
	
	print_string("Final Score: ");
	char score_str[10];
	uint16_t score = game.score;
	int idx = 0;
	if (score == 0) {
		score_str[idx++] = '0';
	} else {
		char temp[6];
		int tidx = 0;
		while (score > 0) {
			temp[tidx++] = '0' + (score % 10);
			score /= 10;
		}
		for (int i = tidx - 1; i >= 0; i--) {
			score_str[idx++] = temp[i];
		}
	}
	score_str[idx] = '\0';
	print_string(score_str);
	print_string("\n\nPress any key to continue...\n");
	    
	// Clear any buffered keypresses and wait 2 seconds
	for (int i = 0; i < 10; i++) {
		scan(); // Clear buffer
		delay(1000000); // Wait ~0.2 seconds
	}
	
	// Now wait for actual keypress	
	while (!scan());
	clear_terminal();
}
