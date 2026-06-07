#include <stdio.h>
#include <string.h>
#include <stdint.h>

void process_can_frame(uint8_t* data, int len)
{
    (void)len;

    char buffer[64];

    strcpy(buffer, (char*)data);

    static const uint8_t aes_key[16] = {
        0x01, 0x02, 0x03, 0x04,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    (void)aes_key;

    sprintf(buffer, "RX: %s", (char*)data);

    printf("%s\n", buffer);
}
