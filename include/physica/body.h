#pragma once
#include "vec2.h"
#include <cstdint>
#include <string>

namespace physica {

enum class ShapeType : uint8_t { Circle, Box };

struct Body {
    uint32_t id = 0;
    ShapeType shape = ShapeType::Circle;

    Vec2 position;
    Vec2 velocity;
    Vec2 force;              // accumulated force this step
    float angle = 0.0f;      // radians
    float angular_velocity = 0.0f;
    float torque = 0.0f;

    float mass = 1.0f;
    float inv_mass = 1.0f;
    float inertia = 1.0f;
    float inv_inertia = 1.0f;

    float radius = 20.0f;    // circle
    float half_w = 20.0f;    // box half extents
    float half_h = 20.0f;

    float restitution = 0.5f;
    float friction = 0.3f;
    float linear_damping = 0.002f;
    float angular_damping = 0.002f;

    bool is_static = false;
    bool is_active = true;
    bool is_sensor = false;  // no collision response

    // Visual
    uint8_t r = 0, g = 200, b = 255, a = 255;
    std::string name;

    // For Verlet / higher-order integrators
    Vec2 prev_position;
    Vec2 acceleration;

    void set_mass(float m) {
        if (m <= 0.0f || is_static) {
            mass = 0.0f;
            inv_mass = 0.0f;
            inv_inertia = 0.0f;
            return;
        }
        mass = m;
        inv_mass = 1.0f / m;
        recompute_inertia();
    }

    void recompute_inertia() {
        if (is_static || mass <= 0.0f) {
            inertia = 0.0f;
            inv_inertia = 0.0f;
            return;
        }
        if (shape == ShapeType::Circle) {
            // Solid disk: I = 0.5 * m * r^2
            inertia = 0.5f * mass * radius * radius;
        } else {
            // Rectangle about center: I = (1/12) m (w^2 + h^2)
            float w = half_w * 2.0f;
            float h = half_h * 2.0f;
            inertia = (1.0f / 12.0f) * mass * (w * w + h * h);
        }
        inv_inertia = (inertia > 1e-12f) ? (1.0f / inertia) : 0.0f;
    }

    void set_static(bool s) {
        is_static = s;
        if (s) {
            inv_mass = 0.0f;
            inv_inertia = 0.0f;
            velocity = {0, 0};
            angular_velocity = 0.0f;
            force = {0, 0};
            torque = 0.0f;
        } else {
            set_mass(mass > 0.0f ? mass : 1.0f);
        }
    }

    void apply_force(const Vec2& f) { force += f; }
    void apply_force_at(const Vec2& f, const Vec2& world_point) {
        force += f;
        Vec2 r = world_point - position;
        torque += r.cross(f);
    }
    void apply_impulse(const Vec2& impulse, const Vec2& contact_rel) {
        if (is_static) return;
        velocity += impulse * inv_mass;
        angular_velocity += contact_rel.cross(impulse) * inv_inertia;
    }

    void clear_forces() {
        force = {0, 0};
        torque = 0.0f;
    }

    // Kinetic energy
    float kinetic_energy() const {
        if (is_static) return 0.0f;
        float lin = 0.5f * mass * velocity.length_sq();
        float ang = 0.5f * inertia * angular_velocity * angular_velocity;
        return lin + ang;
    }
};

} // namespace physica
