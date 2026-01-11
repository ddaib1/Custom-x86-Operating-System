#ifndef COMMAND_HEADER_GUARD
#define COMMAND_HEADER_GUARD

#define MAX_COMMAND_LENGTH 64
#define MAX_OPTIONS_LENGTH 128
#define MAX_LINE_LENGTH 196

// Command structure
typedef struct {
	char command[MAX_COMMAND_LENGTH];
	char options[MAX_OPTIONS_LENGTH];
} commandline;

// Command parsing and handling functions
void parse_command_line(char *input, commandline *cmd);
void handle_command(commandline *cmd);

#endif
