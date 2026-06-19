#include <algorithm> // For std::clamp (C++17)

class PIDController {
private:
    float kp, ki, kd;
    float integral;
    float previous_error;
    float max_output;
    float max_integral; // Anti-windup limit

public:
    PIDController(float p, float i, float d, float max_out, float max_int) 
        : kp(p), ki(i), kd(d), integral(0.0f), previous_error(0.0f), 
          max_output(max_out), max_integral(max_int) {}

    float update(float setpoint, float measurement, float dt) {
        float error = setpoint - measurement;

        // Proportional term
        float p_term = kp * error;

        // Integral term with anti-windup protection
        integral += error * dt;
        // Bound the integral so it doesn't spool up to infinity
        integral = std::clamp(integral, -max_integral, max_integral);
        float i_term = ki * integral;

        // Derivative term (rate of change of error)
        float derivative = (error - previous_error) / dt;
        float d_term = kd * derivative;

        previous_error = error;

        // Calculate total output and clamp it to physical actuator limits
        float output = p_term + i_term + d_term;
        return std::clamp(output, -max_output, max_output);
    }
    
    void reset() {
        integral = 0.0f;
        previous_error = 0.0f;
    }
};