#ifndef _UART_PARASE_H_
#define _UART_PARASE_H_

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define PAYLOAD_BUF_LEN                   (32U)

#define SOF                               (0xAA)
#define RETURN_CODE_COMPLETE              (1U)
#define RETURN_CODE_STILL_PROCESS         (0U)
#define RETURN_CODE_CKSUM_MISMATCH        (-1)
#define RETURN_CODE_TIMEOUT               (-2)


typedef enum {
    frame_start_of_byte = 0,
    frame_command,
    frame_length,
    frame_payload_receive,
    frame_checksum
}uart_parser_state_en;

typedef struct {
    uart_parser_state_en parser_state;
    uint8_t cmd;
    uint8_t len;
    uint8_t payload[PAYLOAD_BUF_LEN];
    uint8_t cksum;
    uint8_t payload_index;
    uint32_t last_timeout_ms;
    uint32_t timeout_ms;
}uart_parser_st;

extern void uart_parser_init(uart_parser_st *up, uint32_t timeout_ms);
extern void feed_uart_data_to_uart_parser(uart_parser_st *up, const uint8_t *byte, const uint32_t *time_arr, uint8_t timeout_len);

#endif