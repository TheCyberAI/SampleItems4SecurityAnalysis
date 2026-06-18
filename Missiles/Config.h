#ifndef CONFIG_H
#define CONFIG_H

#include <cstdint>

// Fixed execution frequency (500 Hz = 2ms period)
constexpr float FLIGHT_LOOP_FREQUENCY_HZ = 500.0f;
constexpr float DELTA_TIME_SEC = 1.0f / FLIGHT_LOOP_FREQUENCY_HZ;

// Physical limits for actuator protection
constexpr float MAX_FIN_DEFLECTION_RAD = 0.523f; // ~30 degrees

struct Vector3D {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
};

enum class FlightPhase : uint8_t {
    PreLaunch,
    Boost,
    Sustain,
    Terminal,
    Failsafe
};

struct TelemetryData {
    Vector3D acceleration;  // m/s^2
    Vector3D angular_rate;  // rad/s
    Vector3D estimated_pos; // m
    Vector3D target_pos;    // m
    bool target_acquired;
};

struct ActuatorOutputs {
    float fin_pitch_rad{0.0f};
    float fin_yaw_rad{0.0f};
    float fin_roll_rad{0.0f};
    bool ignition_signal{false};
};

#endif // CONFIG_H