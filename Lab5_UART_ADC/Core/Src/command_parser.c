/*
 * command_parser.c
 *
 *  Created on: Nov 25, 2026
 *      Author: Admin
 */


#include "command_parser.h"

typedef enum {
    PARSER_INIT,
    PARSER_EXCL,
    PARSER_R,
    PARSER_RS,
    PARSER_RST,
    PARSER_O,
    PARSER_OK
} ParserState;

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static ParserState parser_state = PARSER_INIT;
static uint8_t read_index = 0;

void command_parser_fsm(void) {
    while (read_index != index_buffer) {
        uint8_t c = buffer[read_index++];
        if (read_index == MAX_BUFFER_SIZE) {
            read_index = 0;
        }

        switch (parser_state) {
            case PARSER_INIT:
                if (c == '!') {
                    parser_state = PARSER_EXCL;
                }
                break;

            case PARSER_EXCL:
                if (c == 'R') {
                    parser_state = PARSER_R;
                } else if (c == 'O') {
                    parser_state = PARSER_O;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            case PARSER_R:
                if (c == 'S') {
                    parser_state = PARSER_RS;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            case PARSER_RS:
                if (c == 'T') {
                    parser_state = PARSER_RST;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            case PARSER_RST:
                if (c == '#') {
                    command_data = CMD_RST;
                    command_flag = 1;
                    parser_state = PARSER_INIT;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            case PARSER_O:
                if (c == 'K') {
                    parser_state = PARSER_OK;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            case PARSER_OK:
                if (c == '#') {
                    command_data = CMD_OK;
                    command_flag = 1;
                    parser_state = PARSER_INIT;
                } else if (c == '!') {
                    parser_state = PARSER_EXCL;
                } else {
                    parser_state = PARSER_INIT;
                }
                break;

            default:
                parser_state = PARSER_INIT;
                break;
        }
    }
}
