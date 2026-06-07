#include <stdint.h>

void process_can_frame(uint8_t* data, int len);
void hash_password(char* pwd);

int main(void)
{
    uint8_t can_data[] = "EngineSpeed=3000";

    process_can_frame(can_data, sizeof(can_data));
    hash_password("password123");

    return 0;
}
