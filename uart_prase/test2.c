#include "uart_praser.h"

int main() {

    uart_parser_st parser;
    uart_parser_init(&parser, 50);

    uint8_t test2[] =
    {
        0xAA,
        0x01,
        0x03,
        0x10,

        0xAA,

        0xAA,
        0x05,
        0x01,
        0x7F,
        0x7B
    };

    uint32_t time[] =
    {
        0,
        5,
        10,
        15,

        200,

        200,
        205,
        210,
        215,
        220
    };

    feed_uart_data_to_uart_parser(&parser,test2, time, sizeof(test2));

    return 1;
}