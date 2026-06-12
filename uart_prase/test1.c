#include "uart_praser.h"

int main() {

    uart_parser_st parser;
    uart_parser_init(&parser, 50);

    uint8_t test1[] = {0xAA, 0x01, 0x03,0x10, 0x20, 0x30,0x02};

    uint32_t time1[] = {0, 5, 10, 15, 20, 25, 30};

    feed_uart_data_to_uart_parser(&parser,test1, time1, sizeof(test1));

    return 1;
}