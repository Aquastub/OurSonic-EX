#pragma once

namespace OurSonic {

// Values transcribed from the original JavaScript Sonic.setVariables(water).
// Keep these in one place so the port can be compared against the source.
struct PhysicsProfile {
    float acceleration;
    float deceleration;
    float friction;
    float rollingDeceleration;
    float rollingFriction;
    float slopeFactor;
    float rollingSlopeUp;
    float rollingSlopeDown;
    float jumpImpulse;
    float jumpReleaseImpulse;
    float gravity;
    float airAcceleration;
    float topSpeed;

    [[nodiscard]] static constexpr PhysicsProfile classic() {
        return {
            0.046875F, 0.5F, 0.046875F,
            0.125F, 0.0234375F, 0.125F,
            0.078125F, 0.3125F,
            -6.5F, 0.0F, 0.21875F, 0.09375F, 6.0F
        };
    }

    [[nodiscard]] static constexpr PhysicsProfile underwater() {
        return {
            0.0234375F, 0.25F, 0.0234375F,
            0.125F, 0.01171875F, 0.125F,
            0.078125F, 0.3125F,
            -3.5F, -2.0F, 0.0625F, 0.046875F, 3.0F
        };
    }

    [[nodiscard]] static constexpr PhysicsProfile forWater(bool inWater) {
        return inWater ? underwater() : classic();
    }
};

} // namespace OurSonic
