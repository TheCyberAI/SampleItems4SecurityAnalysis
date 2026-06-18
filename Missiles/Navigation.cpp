#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "Config.h"

class NavigationSystem {
public:
    NavigationSystem() noexcept = default;

    // Kinematic integration step
    void Update(const Vector3D& accel, float dt) noexcept {
        // Simple Euler integration (In production, a Kalman Filter is used)
        velocity_.x += accel.x * dt;
        velocity_.y += accel.y * dt;
        velocity_.z += accel.z * dt;

        position_.x += velocity_.x * dt;
        position_.y += velocity_.y * dt;
        position_.z += velocity_.z * dt;
    }

    Vector3D GetEstimatedPosition() const noexcept { return position_; }

private:
    Vector3D position_{0.0f, 0.0f, 0.0f};
    Vector3D velocity_{0.0f, 0.0f, 0.0f};
};

#endif // NAVIGATION_H