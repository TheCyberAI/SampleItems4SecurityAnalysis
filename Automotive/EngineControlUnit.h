#ifndef ENGINE_CONTROL_UNIT_H
#define ENGINE_CONTROL_UNIT_H

#include "can_frame.h"

class EngineControlUnit {
public:
    EngineControlUnit();
    
    // Called by the system's interrupt or polling loop when a message arrives
    void processIncomingMessage(const CanFrame& frame);
    
    // Getters for other systems to read state
    uint16_t getRpm() const;
    bool isEngineRunning() const;

private:
    uint16_t currentRpm;
    bool engineRunning;
    
    // Internal handler for specific CAN IDs
    void handleEngineStatus(const CanFrame& frame);
};

#endif // ENGINE_CONTROL_UNIT_H