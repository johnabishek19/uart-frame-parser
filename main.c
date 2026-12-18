#include <stdio.h>
#include <stdint.h>
uint8_t crc8_update(uint8_t crc, uint8_t data);

int main(void) {
    uint8_t crc = 0;
    crc = crc8_update(crc, 0x01);
    printf("CRC of 0x01 = 0x%02X\n", crc);

    uint8_t data[] = {0x02, 0x10, 0x05, 0x06};
    crc = 0;
    for (int i = 0; i < 4; i++) crc = crc8_update(crc, data[i]);
    printf("CRC of frame body = 0x%02X\n", crc);
    return 0;
}