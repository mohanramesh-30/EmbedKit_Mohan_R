#include "uart_praser.h"

/* Function declaration */
static void uart_parser_reset(uart_parser_st *up);
static void print_complete_frame(uart_parser_st *up);
static int uart_parser_process_byte(uart_parser_st *up, uint8_t byte, uint32_t current_time_ms);
static void uart_parser_reset(uart_parser_st *up);

/* reset the uart parser structure */
static void uart_parser_reset(uart_parser_st *up) {
    up->parser_state = frame_start_of_byte;
    up->cmd = 0;
    up->len = 0;
    memset(up->payload, 0, PAYLOAD_BUF_LEN);
    up->cksum = 0;
    up->payload_index = 0;
}

/* uart bytes parser one by one*/
static int uart_parser_process_byte(uart_parser_st *up, uint8_t byte, uint32_t current_time_ms) {
    
    // Check for timeout
    if ((current_time_ms - up->last_timeout_ms > up->timeout_ms) && (up->parser_state != frame_start_of_byte)) {
        uart_parser_reset(up);
        return RETURN_CODE_TIMEOUT;
    }

    switch (up->parser_state) {
        case frame_start_of_byte: {
            if (byte == SOF) {
                up->parser_state = frame_command;
                up->cksum = 0; // Reset checksum for new frame
                up->last_timeout_ms = current_time_ms;
            }
        }
        break;
        case frame_command: {
            up->cmd = byte;
            up->parser_state = frame_length;
            up->last_timeout_ms = current_time_ms;
        }
        break;
        case frame_length: {
            
            if (byte > PAYLOAD_BUF_LEN) {
                uart_parser_reset(up);
                return RETURN_CODE_CKSUM_MISMATCH; // Invalid length
            }
            up->len = byte;
            up->payload_index = 0;
            up->parser_state = frame_payload_receive;
            up->last_timeout_ms = current_time_ms;
        }    
        break;
        case frame_payload_receive: {

            up->payload[up->payload_index++] = byte;
            up->last_timeout_ms = current_time_ms;
            
            if (up->payload_index >= up->len) {
                up->parser_state = frame_checksum;
            }
        }
        break;
        case frame_checksum: {
            
            // To find the checksum
            up->cksum ^= up->cmd;
            up->cksum ^= up->len;
            for (uint8_t i = 0; i < up->len; i++) {
                up->cksum ^= up->payload[i];
            }
            // check with received checksum
            if (up->cksum == byte) {
                // reset the uart_parser for next frame
                return RETURN_CODE_COMPLETE; // Frame complete and valid
            } else {
                uart_parser_reset(up);
                return RETURN_CODE_CKSUM_MISMATCH; // Checksum mismatch
            }
        }
        break;
        default: {
            uart_parser_reset(up);
        }
        break;
    }

    return RETURN_CODE_STILL_PROCESS; // Still processing
}

/* received frame print function */
static void print_complete_frame(uart_parser_st *up) {

    printf("Frame received successfully: CMD=0x%02X, LEN=%d\n", up->cmd, up->len);
    printf("payload: {");
    
    for(uint8_t i =0; i< up->len; i++) {
        printf("%02X",up->payload[i]);

        if(i < up->len -1) {
            printf(" ");
        }
    }
    printf("}\n");
}

/*Help to feed the uart praser function */
void feed_uart_data_to_uart_parser(uart_parser_st *up, const uint8_t *byte, const uint32_t *time_arr, uint8_t timeout_len) {

    
    // Simulate feeding bytes to the parser one by one
    for (uint8_t i=0; i<timeout_len; i++) {
        int result = uart_parser_process_byte(up, byte[i], time_arr[i]);

        if (result == RETURN_CODE_COMPLETE) {
            print_complete_frame(up);
            // reset the uart praser for new one
            uart_parser_reset(up);
        }
        else if (result == RETURN_CODE_CKSUM_MISMATCH) {
            printf("Checksum mismatch for CMD=0x%02X\n", up->cmd);
        }
        else if (result == RETURN_CODE_TIMEOUT) {
            printf("Timeout occurred while processing CMD=0x%02X\n", up->cmd);
        }
        else {
            printf("time_ms= %d  byte: 0x%02X\n",up->last_timeout_ms, byte[i]);
        }
    }

}

/* uart parser init function */
void uart_parser_init(uart_parser_st *up, uint32_t timeout_ms) {
    
    uart_parser_reset(up);

    // Set the initial state and timeout
    up->parser_state = frame_start_of_byte;
    up->timeout_ms = timeout_ms;
}

