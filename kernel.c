#include <stdint.h>
#include "console.h"
#include "keyboard.h"
#include "string.h"
#include "command.h"

void main(void) 
{
	set_terminal_font_color(LIGHT_GRAY);
	set_terminal_background_color(BLACK);
	
	clear_terminal();
	
	print_string("Welcome to CustomOS\n");
	print_string("Type 'help' for a list of commands\n\n");
	
	char input_buffer[MAX_LINE_LENGTH];
	commandline cmd;
	uint8_t input_index = 0;
	uint8_t byte;
	
	while (1) {
		// Output prompt
		print_string("~> ");
		        
		// Read command line
		input_index = 0;
		memset(input_buffer, 0, MAX_LINE_LENGTH);
		
		while (1) {
			while (byte = scan()) {
				char ch = charmap[byte];
				
				if (ch == '\n') {
					// Handle Enter key
					print_character('\n');
					input_buffer[input_index] = '\0';
					goto process_command;
				} else if (ch == '\b') {
					// Handle Backspace
					if (input_index > 0) {
						input_index--;
						input_buffer[input_index] = '\0';
						print_character('\b');
					}
				} else if (ch != 0 && input_index < MAX_LINE_LENGTH - 1) {
					// Handle regular characters
					input_buffer[input_index] = ch;
					input_index++;
					print_character(ch);
				}
			}
		}
		
	// Parse and handle command
	process_command:
		if (input_index > 0) {
			parse_command_line(input_buffer, &cmd);
			handle_command(&cmd);
		}
	}
}
