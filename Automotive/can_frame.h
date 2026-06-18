#ifndef CAN_FRAME_H
#define CAN_FRAME_H

#include <cstdint>

// Standard CAN 2.0A frame structure
struct CanFrame {
    uint32_t id;         // CAN Identifier (11-bit or 29-bit)
    uint8_t dlc;         // Data Length Code (0 to 8 bytes)
    uint8_t data[8];     // Payload data
    
    // Constructor to initialize the frame safely
    CanFrame(uint32_t msg_id, uint8_t length, const uint8_t* payload) 
        : id(msg_id), dlc(length > 8 ? 8 : length) {
        for (uint8_t i = 0; i < dlc; ++i) {
            data[i] = payload[i];
        }
    }
};

#endif // CAN_FRAME_H