#include "command_parser.h"

#include <string.h>

#include "main.h"

#define RX_BUFFER_SIZE 30U

typedef enum
{
  WAIT_FOR_START,
  READ_COMMAND
} parser_state_t;

static volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
static volatile uint8_t write_index;
static volatile uint8_t read_index;
static volatile uint8_t discard_input;

static parser_state_t parser_state = WAIT_FOR_START;
static char payload[3];
static uint8_t payload_length;

void command_parser_receive(uint8_t byte)
{
  if (discard_input)
  {
    return;
  }

  uint8_t next_index = (write_index + 1U) % RX_BUFFER_SIZE;
  if (next_index == read_index)
  {
    discard_input = 1;
    return;
  }

  rx_buffer[write_index] = byte;
  write_index = next_index;
}

void command_parser_discard_input(void)
{
  discard_input = 1;
}

command_t command_parser_fsm(void)
{
  while (discard_input || read_index != write_index)
  {
    if (discard_input)
    {
      uint32_t interrupt_state = __get_PRIMASK();
      __disable_irq();
      read_index = write_index;
      discard_input = 0;
      __set_PRIMASK(interrupt_state);
      parser_state = WAIT_FOR_START;
      continue;
    }

    uint8_t byte = rx_buffer[read_index];
    read_index = (read_index + 1U) % RX_BUFFER_SIZE;

    if (byte == '!')
    {
      parser_state = READ_COMMAND;
      payload_length = 0;
    }
    else if (parser_state == READ_COMMAND)
    {
      if (byte == '#')
      {
        parser_state = WAIT_FOR_START;
        if (payload_length == 3U && memcmp(payload, "RST", 3U) == 0)
        {
          return COMMAND_RST;
        }
        if (payload_length == 2U && memcmp(payload, "OK", 2U) == 0)
        {
          return COMMAND_OK;
        }
      }
      else if (payload_length < sizeof(payload))
      {
        payload[payload_length++] = (char)byte;
      }
      else
      {
        parser_state = WAIT_FOR_START;
      }
    }
  }

  return COMMAND_NONE;
}
