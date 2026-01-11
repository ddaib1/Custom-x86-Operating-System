#include <stdint.h>
#include "console.h"
#include "portmap.h"

// VGA display constants
static char* const VGA_BUFFER = (char*) 0xb8000;
static const uint8_t VGA_WIDTH = 80;
static const uint8_t VGA_HEIGHT = 25;

// Terminal font and background color static variables
static enum VGA_Color terminal_font_color = LIGHT_GRAY;
static enum VGA_Color terminal_background_color = BLACK;

// Cursor position tracking static variable
static uint16_t cursor_pos = 0;

// Creates color byte with foreground and background colors
static uint8_t create_color_byte(enum VGA_Color bg, enum VGA_Color fg) 
{
	return (bg << 4) | fg;
}

// Updates the hardware cursor position
static void update_cursor(void)
{
	uint16_t cursor_position = cursor_pos;
	
	// Write lower 8 bits at cursor low register
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t)(cursor_position));
	
	// Write higher 8 bits at cursor high register
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t)(cursor_position >> 8));
}

// Scrolls the screen up by one line
static void scroll_screen(void)
{
	// Move all lines up by one
	for (int i = 0; i < (VGA_WIDTH*(VGA_HEIGHT-1)); i++) {
		VGA_BUFFER[i*2] = VGA_BUFFER[(i+VGA_WIDTH)*2];
		VGA_BUFFER[i*2+1] = VGA_BUFFER[(i+VGA_WIDTH)*2+1];
	}
	
	// Clear the last line
	for (int i = VGA_WIDTH*(VGA_HEIGHT-1); i < VGA_WIDTH*VGA_HEIGHT; i++) {
		VGA_BUFFER[i*2] = ' ';
		VGA_BUFFER[i*2+1] = create_color_byte(terminal_background_color, terminal_font_color);
	}
	
	cursor_pos = VGA_WIDTH*(VGA_HEIGHT-1);
}

// Clears the terminal
void clear_terminal(void) 
{
	cursor_pos = 0;
	
	for (int i = 0; i < (VGA_WIDTH*VGA_HEIGHT); i++) {
		VGA_BUFFER[i*2] = ' ';
		VGA_BUFFER[i*2+1] = create_color_byte(terminal_background_color, terminal_font_color);
	}
	
	update_cursor();
}

// Sets terminal font color
void set_terminal_font_color(enum VGA_Color col) 
{
	terminal_font_color = col;
}

// Sets terminal background color
void set_terminal_background_color(enum VGA_Color col) 
{
	terminal_background_color = col;
}

// Prints a character with custom colors
void print_character_with_color(char c, enum VGA_Color bg_color, enum VGA_Color font_color) 
{
	// Handle next line
	if (c == '\n') {
		cursor_pos = ((cursor_pos/VGA_WIDTH)+1) * VGA_WIDTH;
	} else if (c == '\t') {
	// Handle tab
		cursor_pos = ((cursor_pos/8)+1) * 8;
	} else if (c == '\b') {
	// Handle backspace
		if (cursor_pos > 0) {
			cursor_pos--;
			VGA_BUFFER[cursor_pos*2] = ' ';
			VGA_BUFFER[cursor_pos*2+1] = create_color_byte(bg_color, font_color);
		}
	} else if (c != 0) {
	// Handle regular characters
		VGA_BUFFER[cursor_pos*2] = c;
		VGA_BUFFER[cursor_pos*2+1] = create_color_byte(bg_color, font_color);
		cursor_pos++;
	}
	
	// Check if scrolling is required
	if (cursor_pos >= VGA_WIDTH * VGA_HEIGHT) {
		scroll_screen();
	}
	
	update_cursor();
}

// Prints a character with default colors
void print_character(char c) 
{
	print_character_with_color(c, terminal_background_color, terminal_font_color);
}

// Prints a string with custom colors
void print_string_with_color(char *str, enum VGA_Color bg_color, enum VGA_Color font_color) 
{
	for (int i = 0; str[i] != '\0'; i++) {
		print_character_with_color(str[i], bg_color, font_color);
	}
}

// Prints a string with default colors
void print_string(char *str) 
{
	print_string_with_color(str, terminal_background_color, terminal_font_color);
}

// Prints a line with given colors
void print_line_with_color(char *str, enum VGA_Color bg_color, enum VGA_Color font_color) 
{
	print_string_with_color(str, bg_color, font_color);
	print_character_with_color('\n', bg_color, font_color);
}

// Prints a line with default colors
void print_line(char *str) 
{
	print_line_with_color(str, terminal_background_color, terminal_font_color);
}
