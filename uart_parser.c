#include <stdint.h>
#include "uart_parser.h"

uint8_t crc8_update(uint8_t crc, uint8_t data) {
    crc ^= data;
    for (int i = 0; i < 8; i++) {
        if (crc & 0x80)
            crc = (uint8_t)((crc << 1) ^ 0x07);
        else
            crc = (uint8_t)(crc << 1);
    }
    return crc;
}
void parser_init(parser_t *p) {
    p->state = ST_WAIT_SOF;
    p->len = p->cmd = p->idx = p->crc = 0;
}

parse_result_t parser_feed(parser_t *p, uint8_t b) {
    switch (p->state) {
    case ST_WAIT_SOF:
        if (b == SOF) p->state = ST_LEN;
        break;

    case ST_LEN:
        if (b > MAX_PAYLOAD) {
            p->state = ST_WAIT_SOF;
            return PARSE_LEN_ERR;
        }
        p->len = b;
        p->crc = crc8_update(0, b);
        p->state = ST_CMD;
        break;

        case ST_CMD:
        p->cmd = b;
        p->crc = crc8_update(p->crc, b);
        p->idx = 0;
        p->state = p->len ? ST_PAYLOAD : ST_CRC;
        break;

    case ST_PAYLOAD:
        p->payload[p->idx++] = b;
        p->crc = crc8_update(p->crc, b);
        if (p->idx >= p->len) p->state = ST_CRC;
        break;

    case ST_CRC:
        p->state = ST_WAIT_SOF;
        return (b == p->crc) ? PARSE_OK : PARSE_CRC_ERR;
        break;
    }
    return PARSE_NONE;
}