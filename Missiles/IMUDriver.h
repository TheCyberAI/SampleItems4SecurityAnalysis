#ifndef IMU_DRIVER_H
#define IMU_DRIVER_H

#include "Config.h"

class IMUDriver {
public:
    IMUDriver() noexcept = default;

    // Initialize SPI/I2C peripherals and verify WHO_AM_I registers
    bool Initialize() noexcept {
        // Hardware initialization logic here
        is_initialized_ = true;
        return is_initialized_;
    }

    // Reads raw data, applies calibration biases, and scales to SI units
    Vector3D ReadAccelerometer() noexcept {
        if (!is_initialized_) return Vector3D{};

        // Example memory-mapped register reads (Stubbed)
        int16_t raw_x = 0; 
        int16_t raw_y = 0;
        int16_t raw_z = 0;

        // Convert raw 16-bit ADC counts to m/s^2 (e.g., for a 16g range IMU)
        constexpr float SCALE_FACTOR = 0.00478f; 
        return Vector3D{
            static_cast<float>(raw_x) * SCALE_FACTOR,
            static_cast<float>(raw_y) * SCALE_FACTOR,
            static_cast<float>(raw_z) * SCALE_FACTOR
        };
    }

    Vector3D ReadGyroscope() noexcept {
        // Similar to accelerometer, returning rad/s
        return Vector3D{};
    }

private:
    bool is_initialized_{false};
};

#endif // IMU_DRIVER_H