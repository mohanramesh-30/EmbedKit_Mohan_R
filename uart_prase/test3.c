#include "uart_praser.h"

int main() {

    uart_parser_st parser;
    uart_parser_init(&parser, 50);

    uint8_t test3[] =
    {
        0xAA,
        0x03,
        0x01,
        0x55,
        0x57,

        0xAA,
        0x04,
        0x02,
        0xAA,
        0xBB,
        0x17
    };

    uint32_t time[] =
    {
        0,
        5,
        10,
        15,
        20,

        25,
        30,
        35,
        40,
        45,
        50
    };

    feed_uart_data_to_uart_parser(&parser,test3, time, sizeof(test3));

    return 1;
}