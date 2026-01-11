#ifndef STRING_HEADER_GUARD
#define STRING_HEADER_GUARD
 
#include <stddef.h>

// Core string functions
int memcmp(const void* aptr, const void* bptr, size_t size);
void* memset(void* bufptr, int value, size_t size);
size_t strlen(const char*);
char* strcat(char* d, const char* s);
char* strcpy(char* d, const char* s);
int strcmp(const char * s1, const char * s2);
char *strncat(char *dest, const char *src, size_t n);
char *strncpy(char *dest, const char *src, size_t n);
char *strstr(char *s1, const char *s2);
char *strchr(const char *s, int c);
int strncmp(const char * s1, const char * s2, size_t n);
char *ctos(char s[2], const char c);

// String utility functions
int isupper(char c);
int islower(char c);
int isalpha(char c);
int isspace(char c);
int isdigit(char c);
char *ltrim(char *s);
char *rtrim(char *s);
char *trim(char *s);

#endif
