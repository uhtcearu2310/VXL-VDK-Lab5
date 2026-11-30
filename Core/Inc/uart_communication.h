#ifndef UART_COMMUNICATION_H
#define UART_COMMUNICATION_H

#include "command_parser.h"
#include "stm32f1xx_hal.h"

void uart_communication_fsm(command_t command, ADC_HandleTypeDef *adc,
                            UART_HandleTypeDef *uart);

#endif
