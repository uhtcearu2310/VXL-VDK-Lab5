#include "uart_communication.h"

#include <stdio.h>

#define ACK_TIMEOUT_MS 3000U
#define ADC_TIMEOUT_MS 10U
#define UART_TX_TIMEOUT_MS 50U

typedef enum
{
  WAIT_FOR_REQUEST,
  WAIT_FOR_ACK
} communication_state_t;

static communication_state_t communication_state = WAIT_FOR_REQUEST;
static char packet[sizeof("!ADC=4095#\r\n")];
static uint16_t packet_length;
static uint32_t sent_at;

static void send_packet(UART_HandleTypeDef *uart)
{
  HAL_UART_Transmit(uart, (uint8_t *)packet, packet_length, UART_TX_TIMEOUT_MS);
  sent_at = HAL_GetTick();
}

void uart_communication_fsm(command_t command, ADC_HandleTypeDef *adc,
                            UART_HandleTypeDef *uart)
{
  switch (communication_state)
  {
    case WAIT_FOR_REQUEST:
      if (command == COMMAND_RST && HAL_ADC_PollForConversion(adc, ADC_TIMEOUT_MS) == HAL_OK)
      {
        uint32_t value = HAL_ADC_GetValue(adc);
        int length = snprintf(packet, sizeof(packet), "!ADC=%lu#\r\n", (unsigned long)value);
        if (length > 0 && (size_t)length < sizeof(packet))
        {
          packet_length = (uint16_t)length;
          send_packet(uart);
          communication_state = WAIT_FOR_ACK;
        }
      }
      break;

    case WAIT_FOR_ACK:
      if (command == COMMAND_OK)
      {
        communication_state = WAIT_FOR_REQUEST;
      }
      else if (HAL_GetTick() - sent_at >= ACK_TIMEOUT_MS)
      {
        send_packet(uart);
      }
      break;
  }
}
