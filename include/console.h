#ifndef CONSOLE_HEADER_GUARD
#define CONSOLE_HEADER_GUARD

// VGA Color enumeration
enum VGA_Color {
	BLACK,
	BLUE,
	GREEN,
	CYAN,
	RED,
	PURPLE,
	BROWN,
	LIGHT_GRAY,
	DARK_GRAY,
	LIGHT_BLUE,
	LIGHT_GREEN,
	LIGHT_CYAN,
	LIGHT_RED,
	LIGHT_PURPLE,
	YELLOW,
	WHITE
};

// Default color console functions
void clear_terminal(void);
void print_character(char c);
void print_string(char *str);
void print_line(char *str);

// Custom color console functions
void set_terminal_font_color(enum VGA_Color col);
void set_terminal_background_color(enum VGA_Color col);
void print_character_with_color(char c, enum VGA_Color bg_color, enum VGA_Color font_color);
void print_string_with_color(char *str, enum VGA_Color bg_color, enum VGA_Color font_color);
void print_line_with_color(char *str, enum VGA_Color bg_color, enum VGA_Color font_color);

#endif
