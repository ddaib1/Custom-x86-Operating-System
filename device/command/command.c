#include <stdint.h>
#include "command.h"
#include "console.h"
#include "string.h"
#include "spaceinvaders.h"

// Forward declarations
static void cmd_help(void);
static void cmd_exit(void);
static void cmd_set_font_color(char *options);
static void cmd_set_bg_color(char *options);
static enum VGA_Color parse_color_option(char *option);

// Parses command line into command and options
void parse_command_line(char *input, commandline *cmd)
{
	// Clear the command structure
	memset(cmd->command, 0, MAX_COMMAND_LENGTH);
	memset(cmd->options, 0, MAX_OPTIONS_LENGTH);
	
	char *trimmed = trim((char*)input);
	    
	// Find first space to separate command and options
	char *space = strchr(trimmed, ' ');
	
	if (space == 0) {
		// Copy core command (no options)
		size_t cmd_len = strlen(trimmed);
		if (cmd_len >= MAX_COMMAND_LENGTH) {
			cmd_len = MAX_COMMAND_LENGTH - 1;
		}
		for (size_t i = 0; i < cmd_len; i++) {
			cmd->command[i] = trimmed[i];
		}
	} else {
		// Copy core command (with option)
		size_t cmd_len = space - trimmed;
		if (cmd_len >= MAX_COMMAND_LENGTH) {
			cmd_len = MAX_COMMAND_LENGTH - 1;
		}
		for (size_t i = 0; i < cmd_len; i++) {
			cmd->command[i] = trimmed[i];
		}
		
		// Copy option(s)
		char *opts = trim((char*)(space + 1));
		size_t opts_len = strlen(opts);
		if (opts_len >= MAX_OPTIONS_LENGTH) {
			opts_len = MAX_OPTIONS_LENGTH - 1;
		}
		for (size_t i = 0; i < opts_len; i++) {
			cmd->options[i] = opts[i];
		}
	}
}

// Handles the parsed command
void handle_command(commandline *cmd)
{
	// Check for empty command
	if (strlen(cmd->command) == 0) {
		return;
	}
	
	// Parse and execute the command
	if (strcmp(cmd->command, "help") == 0) {
		cmd_help();
	} else if (strcmp(cmd->command, "exit") == 0) {
		cmd_exit();
	} else if (strcmp(cmd->command, "set-terminal-font-color") == 0) {
		if (strlen(cmd->options) > 0) {
			cmd_set_font_color(cmd->options);
		} else {
			print_string("Error: No color option specified\n");
			print_string("Usage: set-terminal-font-color -<color>\n");
		}
	}
	else if (strcmp(cmd->command, "set-terminal-background-color") == 0) {
		if (strlen(cmd->options) > 0) {
			cmd_set_bg_color(cmd->options);
		} else {
			print_string("Error: No color option specified\n");
			print_string("Usage: set-terminal-background-color -<color>\n");
		}
	} else if (strcmp(cmd->command, "spaceinvaders") == 0) {
		cmd_spaceinvaders();
	} else {
		print_string("Error: Unknown command '");
		print_string(cmd->command);
		print_string("'\n");
		print_string("Type 'help' for a list of available commands\n");
	}
}

// Help command - prints list of available commands
static void cmd_help(void)
{
	print_string("Available commands:\n");
	print_string("	help					- Display this help message\n");
	print_string("	exit					- Exit the kernel and halt CPU\n");
	print_string("	set-terminal-font-color -<color>	- Change font color\n");
	print_string("	set-terminal-background-color -<color>	- Change background color\n");
	print_string("	spaceinvaders				- Play Space Invaders\n");
	print_string("\nAvailable colors:\n");
	print_string("	black, blue, green, cyan, red, purple, brown\n");
	print_string("	light-gray, dark-gray, light-blue, light-green\n");
 	print_string("	light-cyan, light-red, light-purple, yellow, white\n");
	print_string("\nExample: set-terminal-font-color -light-green\n");
}

// Exit command - returns from kernel and halts
static void cmd_exit(void)
{
	print_string("Exiting kernel...\n");
	__asm__ __volatile__("cli; hlt");
	while(1);
}

// Set terminal font color command
static void cmd_set_font_color(char *options)
{
	enum VGA_Color col = parse_color_option(options);
	
	if (col == (enum VGA_Color)-1) {
		print_string("Error: Invalid color option '");
		print_string(options);
		print_string("'\n");
		print_string("Usage: set-terminal-font-color -<color>\n");
		print_string("Type 'help' for a list of valid colors\n");
        return;
	}
	
	set_terminal_font_color(col);
	print_string("Font color changed\n");
}

// Set terminal background color command
static void cmd_set_bg_color(char *options)
{
	enum VGA_Color col = parse_color_option(options);
	
	if (col == (enum VGA_Color)-1) {
		print_string("Error: Invalid color option '");
		print_string(options);
		print_string("'\n");
		print_string("Usage: set-terminal-background-color -<color>\n");
		print_string("Type 'help' for a list of valid colors\n");
		return;
	}
	
	set_terminal_background_color(col);
	print_string("Background color changed\n");
}

// Parses color option (expects format: -<color>)
static enum VGA_Color parse_color_option(char *option)
{
	// Skip leading whitespace
	while (isspace(*option)) {
		option++;
	}
	
	// Confirm starting '-'
	if (*option != '-') {
		return (enum VGA_Color)-1;
	}
	option++;
	
	// Parse the color name
	if (strcmp(option, "black") == 0) {
		return BLACK;
	} else if (strcmp(option, "blue") == 0) {
		return BLUE;
	} else if (strcmp(option, "green") == 0) {
		return GREEN;
	} else if (strcmp(option, "cyan") == 0) {
		return CYAN;
	} else if (strcmp(option, "red") == 0) {
		return RED;
	} else if (strcmp(option, "purple") == 0) {
		return PURPLE;
	} else if (strcmp(option, "brown") == 0) {
		return BROWN;
	} else if (strcmp(option, "light-gray") == 0) {
		return LIGHT_GRAY;
	} else if (strcmp(option, "dark-gray") == 0) {
		return DARK_GRAY;
	} else if (strcmp(option, "light-blue") == 0) {
		return LIGHT_BLUE;
	} else if (strcmp(option, "light-green") == 0) {
		return LIGHT_GREEN;
	} else if (strcmp(option, "light-cyan") == 0) {
		return LIGHT_CYAN;
	} else if (strcmp(option, "light-red") == 0) {
		return LIGHT_RED;
	} else if (strcmp(option, "light-purple") == 0) {
		return LIGHT_PURPLE;
	} else if (strcmp(option, "yellow") == 0) {
		return YELLOW;
	} else if (strcmp(option, "white") == 0) {
		return WHITE;
	}
	
	// Invalid color
	return (enum VGA_Color)-1;
}
