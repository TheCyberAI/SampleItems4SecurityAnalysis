#include <cstdint>

// --- Data Structures & Strong Types ---
struct Vector3D {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
};

enum class MissileState : uint8_t {
    PreLaunch,
    Boost,
    Sustain,
    Terminal,
    SafeMode
};

struct SensorData {
    Vector3D acceleration; // From IMU (m/s^2)
    Vector3D angular_rate; // From Gyro (rad/s)
    Vector3D target_pos;   // From Seeker/Radar
    Vector3D current_pos;  // Estimated position
};

struct ActuatorCommands {
    float fin_pitch{0.0f};
    float fin_yaw{0.0f};
    float fin_roll{0.0f};
    bool rocket_motor_ignite{false};
};

// --- Hardware Interface Stubs ---
// In reality, these read/write to memory-mapped registers or SPI/I2C buses.
class HardwareInterface {
public:
    static SensorData ReadSensors() noexcept {
        // Polling registers or reading DMA buffers
        return SensorData{}; 
    }
    
    static void WriteActuators(const ActuatorCommands& cmd) noexcept {
        // Output PWM signals to fin servos and GPIO to ignition pyros
    }
};

// --- Flight Control Logic ---
class FlightController {
public:
    FlightController() noexcept = default;

    // Core periodic execution step (Called by Timer Interrupt or RTOS Task)
    void Step(const SensorData& sensors) noexcept {
        switch (state_) {
            case MissileState::PreLaunch:
                EvaluateLaunchConditions(sensors);
                break;
                
            case MissileState::Boost:
            case MissileState::Sustain:
            case MissileState::Terminal:
                ExecuteGuidanceAndControl(sensors);
                break;
                
            case MissileState::SafeMode:
                NeutralizeControls();
                break;
        }
    }

private:
    MissileState state_{MissileState::PreLaunch};
    ActuatorCommands commands_{};
    
    // Proportional-Integral-Derivative (PID) constants for fins
    const float Kp{1.5f}; 
    const float Kd{0.5f};
    float previous_pitch_error{0.0f};

    void EvaluateLaunchConditions(const SensorData& sensors) noexcept {
        // Check if target is locked and telemetry is healthy
        // If external launch command received:
        state_ = MissileState::Boost;
        commands_.rocket_motor_ignite = true;
    }

    void ExecuteGuidanceAndControl(const SensorData& sensors) noexcept {
        // 1. Guidance Law (e.g., Proportional Navigation)
        // Calculate the error line-of-sight between current position and target
        float pitch_error = sensors.target_pos.y - sensors.current_pos.y;
        float yaw_error   = sensors.target_pos.z - sensors.current_pos.z;

        // 2. Control Law (Simplified PD loop for Fin Actuation)
        float pitch_derivative = pitch_error - previous_pitch_error;
        
        commands_.fin_pitch = (pitch_error * Kp) + (pitch_derivative * Kd);
        commands_.fin_yaw   = yaw_error * Kp; // Simplified
        commands_.fin_roll  = sensors.angular_rate.x * -0.1f; // Counter roll

        // Save state for next derivative step
        previous_pitch_error = pitch_error;

        // 3. Command Actuators
        HardwareInterface::WriteActuators(commands_);
    }

    void NeutralizeControls() noexcept {
        commands_ = ActuatorCommands{}; // All zeros, motor off
        HardwareInterface::WriteActuators(commands_);
    }
};

// --- Real-Time Execution Environment ---
// Global/Static instantiation to avoid runtime heap allocation
static FlightController g_flight_controller;

// This interrupt service routine (ISR) triggers via a hardware timer
// precisely every 2 milliseconds (500 Hz).
extern "C" void TIM3_IRQHandler() {
    // Clear interrupt flags...
    
    // Read
    SensorData current_telemetry = HardwareInterface::ReadSensors();
    
    // Process & Write
    g_flight_controller.Step(current_telemetry);
}