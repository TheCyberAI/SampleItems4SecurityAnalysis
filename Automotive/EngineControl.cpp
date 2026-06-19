#include "EngineControlUnit.h"

// Example static CAN ID assigned to engine data by the vehicle's architecture network
constexpr uint32_t CAN_ID_ENGINE_DATA = 0x1A6;

EngineControlUnit::EngineControlUnit() : currentRpm(0), engineRunning(false) {}

void EngineControlUnit::processIncomingMessage(const CanFrame& frame) {
    // Route the message based on its CAN ID
    switch (frame.id) {
        case CAN_ID_ENGINE_DATA:
            handleEngineStatus(frame);
            break;
        // Add other cases for temperatures, throttle position, etc.
        default:
            // Ignore messages not relevant to this ECU
            break;
    }
}

void EngineControlUnit::handleEngineStatus(const CanFrame& frame) {
    // Ensure the message has enough data before parsing
    if (frame.dlc >= 2) {
        // Example payload parsing: 
        // Byte 0 & 1 represent RPM (Big Endian format)
        currentRpm = (static_cast<uint16_t>(frame.data[0]) << 8) | frame.data[1];
        
        // Update operational state based on RPM
        if (currentRpm > 0) {
            engineRunning = true;
        } else {
            engineRunning = false;
        }
    }
}

uint16_t EngineControlUnit::getRpm() const {
    return currentRpm;
}

bool EngineControlUnit::isEngineRunning() const {
    return engineRunning;
}