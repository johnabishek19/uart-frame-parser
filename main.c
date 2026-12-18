#include <stdio.h>
#include "uart_parser.h"

static void feed_all(parser_t *p, const uint8_t *buf, int n, const char *name) {
    for (int i = 0; i < n; i++) {
        parse_result_t r = parser_feed(p, buf[i]);
        if (r == PARSE_OK)
            printf("[%s] OK  cmd=0x%02X len=%u\n", name, p->cmd, p->len);
        else if (r == PARSE_CRC_ERR)
            printf("[%s] CRC error\n", name);
        else if (r == PARSE_LEN_ERR)
            printf("[%s] Length error\n", name);
    }
}

int main(void) {
    parser_t p;
    parser_init(&p);

    uint8_t good[]    = {0xAA, 0x02, 0x10, 0x05, 0x06, 0xDD};
    uint8_t badcrc[]  = {0xAA, 0x02, 0x10, 0x05, 0x06, 0xDE};
    uint8_t noise[]   = {0x00, 0x55, 0xFF, 0x13};
    uint8_t badlen[]  = {0xAA, 0xFF, 0x01};

    feed_all(&p, good,   6, "valid");
    feed_all(&p, badcrc, 6, "bad crc");
    feed_all(&p, noise,  4, "noise");
    feed_all(&p, good,   6, "after noise");
    feed_all(&p, good,   3, "split-a");
    feed_all(&p, good + 3, 3, "split-b");
    feed_all(&p, badlen, 3, "bad len");
    return 0;
}