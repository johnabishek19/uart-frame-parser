#ifndef UART_PARSER_H
#define UART_PARSER_H
#include <stdint.h>

#define SOF          0xAA
#define MAX_PAYLOAD  32

typedef enum { ST_WAIT_SOF, ST_LEN, ST_CMD, ST_PAYLOAD, ST_CRC } state_t;
typedef enum { PARSE_NONE, PARSE_OK, PARSE_CRC_ERR, PARSE_LEN_ERR } parse_result_t;

typedef struct {
    state_t state;
    uint8_t len, cmd, idx, crc;
    uint8_t payload[MAX_PAYLOAD];
} parser_t;

void           parser_init(parser_t *p);
parse_result_t parser_feed(parser_t *p, uint8_t byte);
uint8_t        crc8_update(uint8_t crc, uint8_t data);

#endif