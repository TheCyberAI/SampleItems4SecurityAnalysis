enum class FlightState {
    PRE_FLIGHT,
    ASCENT,
    CRUISE,
    DESCENT,
    FAULT_MODE // Critical fallback state
};

class FlightController {
private:
    FlightState currentState = FlightState::PRE_FLIGHT;
    float currentAltitude = 0.0f;

public:
    void update(float altitude) {
        currentAltitude = altitude;
        
        // Deterministic state transitions
        switch (currentState) {
            case FlightState::PRE_FLIGHT:
                if (systemCheckPassed()) {
                    currentState = FlightState::ASCENT;
                }
                break;
                
            case FlightState::ASCENT:
                if (currentAltitude > 10000.0f) {
                    currentState = FlightState::CRUISE;
                } else if (detectAnomaly()) {
                    triggerSafemode();
                    currentState = FlightState::FAULT_MODE;
                }
                break;
                
            // ... handle other states ...
            
            default:
                // MISRA C++ requires all cases to be handled
                triggerSafemode();
                currentState = FlightState::FAULT_MODE;
                break;
        }
    }

private:
    bool systemCheckPassed() { return true; /* Mock check */ }
    bool detectAnomaly() { return false; /* Mock check */ }
    void triggerSafemode() { /* Deploy parachute, cut throttle, etc. */ }
};