# C_test
UART Frame Parser

# Author:
    Mohan R

# Description: 
    UART frame parser implemented using a state machine with support for SOF detection, payload length validation, checksum verification, inter-byte timeout handling and automatic recovery from corrupted frames.

# Source files
Files: uart_parser.c
    Contains the UART parser implementation, state machine logic, checksum verification, timeout handling, and test execution.

uart_parser.h
    Contains parser data structures, macros, enumerations, and function declarations.


# Test Cases Implemented
    1. Clean Valid Frame
    2. Timeout Mid-Frame and Recovery
    3. Two Valid Frames Back-to-Back
    4. Timeout Disabled (Checksum Error Demonstration)

test1.c file:
    contains the Test case-1
    Build in linux: gcc -std=c99 -Wall -o test1 test1.c uart_praser.c

test2.c file:
    contains the Test case-2
    Build in linux: gcc -std=c99 -Wall -o test2 test2.c uart_praser.c

test3.c file:
    contains the Test case-3 
    Build in linux: gcc -std=c99 -Wall -o test3 test3.c uart_praser.c

test4.c file:
    contains the Test case-4
    Build in linux: gcc -std=c99 -Wall -o test1 test1.c uart_praser.c
