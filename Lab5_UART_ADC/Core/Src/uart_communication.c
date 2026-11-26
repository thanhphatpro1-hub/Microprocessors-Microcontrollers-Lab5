/*
 * uart_communication.c
 *
 *  Created on: Nov 25, 2026
 *      Author: Admin
 */


#include "uart_communication.h"
#include "command_parser.h"
#include "software_timer.h"
#include <stdio.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
    UART_IDLE,
    UART_SEND_ADC,
    UART_WAIT_OK
} UartCommState;

static UartCommState comm_state = UART_IDLE;
static uint32_t adc_value = 0;
static char tx_buffer[32];

void uart_communication_fsm(void) {
    switch (comm_state) {
        case UART_IDLE:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_RST) {
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    comm_state = UART_SEND_ADC;
                }
            }
            break;

        case UART_SEND_ADC: {
            int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", (unsigned long)adc_value);
            HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)len, 1000);
            setTimer0(3000);
            comm_state = UART_WAIT_OK;
            break;
        }

        case UART_WAIT_OK:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_OK) {
                    comm_state = UART_IDLE;
                }
            } else if (timer0_flag == 1) {
                comm_state = UART_SEND_ADC;
            }
            break;

        default:
            comm_state = UART_IDLE;
            break;
    }
}
