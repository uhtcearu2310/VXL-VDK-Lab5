#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <stdint.h>

typedef enum
{
  COMMAND_NONE,
  COMMAND_RST,
  COMMAND_OK
} command_t;

void command_parser_receive(uint8_t byte);
void command_parser_discard_input(void);
command_t command_parser_fsm(void);

#endif
