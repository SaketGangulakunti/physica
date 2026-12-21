#pragma once
#include "body.h"
#include "vec2.h"
#include <vector>
#include <memory>
#include <string>
#include <functional>
#include <array>

namespace physica {

struct Contact {
    Body* a = nullptr;
    Body* b = nullptr;
    Vec2 normal;           // from a to b
    float penetration = 0.0f;
    Vec2 contact_point;
    float restitution = 0.5f;
    float friction = 0.3f;
    // Accumulated impulses for warm-starting (advanced)
    float normal_impulse = 0.0f;
    float tangent_impulse = 0.0f;
};

struct Spring {
    Body* a = nullptr;
    Body* b = nullptr;
    float rest_length = 100.0f;
    float stiffness = 50.0f;
    float damping = 2.0f;
    bool active = true;
};

enum class Integrator : uint8_t {
    SemiImplicitEuler = 0,
    VelocityVerlet    = 1
};

struct WorldConfig {
    Vec2 gravity = {0.0f, 980.0f};
    float time_step = 1.0f / 120.0f;   // higher default for accuracy
    int velocity_iterations = 12;
    int position_iterations = 4;
    float world_width = 1280.0f;
    float world_height = 720.0f;
    bool enable_walls = true;
    Integrator integrator = Integrator::SemiImplicitEuler;
    float baumgarte = 0.2f;            // position correction factor
    float slop = 0.01f;                // allowed penetration
    bool enable_warm_start = true;
    float air_density = 0.0f;          // optional quadratic drag (0 = off)
};

struct EnergyStats {
    float kinetic = 0.0f;
    float potential = 0.0f;   // mgh relative to bottom
    float total = 0.0f;
};

class World {
public:
    World();
    explicit World(const WorldConfig& cfg);

    Body* create_circle(float x, float y, float radius, float mass = 1.0f);
    Body* create_box(float x, float y, float w, float h, float mass = 1.0f);
    Body* create_static_circle(float x, float y, float radius);
    Body* create_static_box(float x, float y, float w, float h);

    Spring* create_spring(Body* a, Body* b, float rest_length, float stiffness, float damping = 1.0f);

    void remove_body(uint32_t id);
    void clear();

    void step(float dt);
    void step(); // uses config.time_step

    const std::vector<std::unique_ptr<Body>>& bodies() const { return bodies_; }
    const std::vector<Spring>& springs() const { return springs_; }
    WorldConfig& config() { return config_; }
    const WorldConfig& config() const { return config_; }

    size_t body_count() const { return bodies_.size(); }
    float simulation_time() const { return sim_time_; }
    int step_count() const { return step_count_; }

    EnergyStats compute_energy() const;

    void load_experiment(const std::string& name);
    std::vector<std::string> available_experiments() const;

private:
    WorldConfig config_;
    std::vector<std::unique_ptr<Body>> bodies_;
    std::vector<Spring> springs_;
    std::vector<Contact> contacts_;
    uint32_t next_id_ = 1;
    float sim_time_ = 0.0f;
    int step_count_ = 0;

    void apply_forces(float dt);
    void apply_springs();
    void integrate_semi_implicit(float dt);
    void integrate_verlet(float dt);
    void detect_collisions();
    void resolve_velocity();
    void resolve_positions();
    void apply_wall_collisions();
    bool circle_circle(Body* a, Body* b, Contact& c) const;
    bool circle_box(Body* circle, Body* box, Contact& c) const;
};

} // namespace physica
