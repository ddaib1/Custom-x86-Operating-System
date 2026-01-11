#ifndef PORTMAP_HEADER_GUARD
#define PORTMAP_HEADER_GUARD

#include <stdint.h>

// Port communication functions
uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t val);

#endif
