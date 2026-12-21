#include "physica/world.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace physica {

World::World() : World(WorldConfig{}) {}
World::World(const WorldConfig& cfg) : config_(cfg) {}

Body* World::create_circle(float x, float y, float radius, float mass) {
    auto body = std::make_unique<Body>();
    body->id = next_id_++;
    body->shape = ShapeType::Circle;
    body->position = {x, y};
    body->prev_position = {x, y};
    body->radius = radius;
    body->set_mass(mass);
    body->name = "Circle_" + std::to_string(body->id);
    Body* ptr = body.get();
    bodies_.push_back(std::move(body));
    return ptr;
}

Body* World::create_box(float x, float y, float w, float h, float mass) {
    auto body = std::make_unique<Body>();
    body->id = next_id_++;
    body->shape = ShapeType::Box;
    body->position = {x, y};
    body->prev_position = {x, y};
    body->half_w = w * 0.5f;
    body->half_h = h * 0.5f;
    body->set_mass(mass);
    body->name = "Box_" + std::to_string(body->id);
    Body* ptr = body.get();
    bodies_.push_back(std::move(body));
    return ptr;
}

Body* World::create_static_circle(float x, float y, float radius) {
    Body* b = create_circle(x, y, radius, 0.0f);
    b->set_static(true);
    return b;
}

Body* World::create_static_box(float x, float y, float w, float h) {
    Body* b = create_box(x, y, w, h, 0.0f);
    b->set_static(true);
    return b;
}

Spring* World::create_spring(Body* a, Body* b, float rest_length, float stiffness, float damping) {
    springs_.push_back({a, b, rest_length, stiffness, damping, true});
    return &springs_.back();
}

void World::remove_body(uint32_t id) {
    bodies_.erase(std::remove_if(bodies_.begin(), bodies_.end(),
        [id](const auto& b) { return b->id == id; }), bodies_.end());
    springs_.erase(std::remove_if(springs_.begin(), springs_.end(),
        [id](const Spring& s) {
            return (s.a && s.a->id == id) || (s.b && s.b->id == id);
        }), springs_.end());
}

void World::clear() {
    bodies_.clear();
    springs_.clear();
    contacts_.clear();
    sim_time_ = 0.0f;
    step_count_ = 0;
    next_id_ = 1;
}

void World::step() { step(config_.time_step); }

void World::step(float dt) {
    if (dt <= 0.0f) return;

    apply_forces(dt);
    apply_springs();

    if (config_.integrator == Integrator::VelocityVerlet)
        integrate_verlet(dt);
    else
        integrate_semi_implicit(dt);

    detect_collisions();

    for (int i = 0; i < config_.velocity_iterations; ++i)
        resolve_velocity();

    for (int i = 0; i < config_.position_iterations; ++i)
        resolve_positions();

    if (config_.enable_walls)
        apply_wall_collisions();

    sim_time_ += dt;
    ++step_count_;
}

void World::apply_forces(float /*dt*/) {
    for (auto& b : bodies_) {
        if (!b->is_active || b->is_static) continue;
        b->clear_forces();
        // Gravity
        b->apply_force(config_.gravity * b->mass);
        // Optional quadratic air drag
        if (config_.air_density > 0.0f) {
            float speed = b->velocity.length();
            if (speed > 1e-6f) {
                float area = (b->shape == ShapeType::Circle)
                    ? (3.14159265f * b->radius * b->radius)
                    : (4.0f * b->half_w * b->half_h);
                // Cd approximated ~0.47 for sphere
                float drag_mag = 0.5f * config_.air_density * 0.47f * area * speed * speed;
                b->apply_force(-b->velocity.normalized() * drag_mag);
            }
        }
    }
}

void World::apply_springs() {
    for (auto& s : springs_) {
        if (!s.active || !s.a || !s.b) continue;
        Vec2 delta = s.b->position - s.a->position;
        float dist = delta.length();
        if (dist < 1e-8f) continue;
        Vec2 dir = delta / dist;
        float stretch = dist - s.rest_length;
        float force_mag = s.stiffness * stretch;
        // Relative velocity damping along the spring axis
        Vec2 rel_vel = s.b->velocity - s.a->velocity;
        force_mag += s.damping * rel_vel.dot(dir);
        Vec2 force = dir * force_mag;
        if (!s.a->is_static) s.a->apply_force(force);
        if (!s.b->is_static) s.b->apply_force(-force);
    }
}

void World::integrate_semi_implicit(float dt) {
    for (auto& b : bodies_) {
        if (!b->is_active || b->is_static) continue;
        Vec2 accel = b->force * b->inv_mass;
        b->velocity += accel * dt;
        // damping
        b->velocity *= (1.0f - b->linear_damping);
        b->position += b->velocity * dt;

        float ang_accel = b->torque * b->inv_inertia;
        b->angular_velocity += ang_accel * dt;
        b->angular_velocity *= (1.0f - b->angular_damping);
        b->angle += b->angular_velocity * dt;

        b->acceleration = accel;
        b->prev_position = b->position - b->velocity * dt; // approx
    }
}

void World::integrate_verlet(float dt) {
    // Velocity Verlet variant for better energy behaviour
    float dt2 = dt * dt;
    for (auto& b : bodies_) {
        if (!b->is_active || b->is_static) continue;
        Vec2 accel = b->force * b->inv_mass;
        // x_{n+1} = x_n + v_n dt + 0.5 a_n dt^2
        b->position += b->velocity * dt + accel * (0.5f * dt2);
        // v_{n+1} = v_n + 0.5 (a_n + a_{n+1}) dt  (a_{n+1} approx a_n for force-dependent)
        b->velocity += accel * dt;
        b->velocity *= (1.0f - b->linear_damping);

        float ang_accel = b->torque * b->inv_inertia;
        b->angle += b->angular_velocity * dt + 0.5f * ang_accel * dt2;
        b->angular_velocity += ang_accel * dt;
        b->angular_velocity *= (1.0f - b->angular_damping);

        b->acceleration = accel;
    }
}

bool World::circle_circle(Body* a, Body* b, Contact& c) const {
    Vec2 delta = b->position - a->position;
    float dist_sq = delta.length_sq();
    float rsum = a->radius + b->radius;
    if (dist_sq >= rsum * rsum) return false;
    float dist = std::sqrt(std::max(dist_sq, 1e-12f));
    c.a = a; c.b = b;
    c.normal = delta / dist;
    c.penetration = rsum - dist;
    c.contact_point = a->position + c.normal * a->radius;
    c.restitution = std::min(a->restitution, b->restitution);
    c.friction = std::sqrt(std::max(0.0f, a->friction * b->friction));
    return true;
}

bool World::circle_box(Body* circle, Body* box, Contact& c) const {
    // AABB (rotation ignored for boxes in this version for stability)
    Vec2 local = circle->position - box->position;
    float cx = std::max(-box->half_w, std::min(box->half_w, local.x));
    float cy = std::max(-box->half_h, std::min(box->half_h, local.y));
    Vec2 closest = {cx, cy};
    Vec2 delta = local - closest;
    float dist_sq = delta.length_sq();
    float r = circle->radius;
    if (dist_sq >= r * r && dist_sq > 1e-12f) return false;

    float dist = std::sqrt(std::max(dist_sq, 1e-12f));
    if (dist < 1e-8f) {
        // Centre inside box – push out along shallowest axis
        float dx = box->half_w - std::abs(local.x);
        float dy = box->half_h - std::abs(local.y);
        if (dx < dy) {
            c.normal = {local.x > 0 ? 1.0f : -1.0f, 0.0f};
            c.penetration = r + dx;
        } else {
            c.normal = {0.0f, local.y > 0 ? 1.0f : -1.0f};
            c.penetration = r + dy;
        }
    } else {
        c.normal = delta / dist;
        c.penetration = r - dist;
    }
    c.a = circle; c.b = box;
    c.contact_point = box->position + closest;
    c.restitution = std::min(circle->restitution, box->restitution);
    c.friction = std::sqrt(std::max(0.0f, circle->friction * box->friction));
    return true;
}

void World::detect_collisions() {
    contacts_.clear();
    const size_t n = bodies_.size();
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            Body* a = bodies_[i].get();
            Body* b = bodies_[j].get();
            if (!a->is_active || !b->is_active) continue;
            if (a->is_static && b->is_static) continue;
            if (a->is_sensor || b->is_sensor) continue;

            Contact c;
            bool hit = false;
            if (a->shape == ShapeType::Circle && b->shape == ShapeType::Circle) {
                hit = circle_circle(a, b, c);
            } else if (a->shape == ShapeType::Circle && b->shape == ShapeType::Box) {
                hit = circle_box(a, b, c);
            } else if (a->shape == ShapeType::Box && b->shape == ShapeType::Circle) {
                hit = circle_box(b, a, c);
                if (hit) c.normal = -c.normal;
            }
            // Box-box omitted for numerical robustness in v0.1.x
            if (hit && c.penetration > 0.0f) {
                contacts_.push_back(c);
            }
        }
    }
}

void World::resolve_velocity() {
    for (auto& c : contacts_) {
        Body* a = c.a;
        Body* b = c.b;
        if (!a || !b) continue;

        // Relative velocity at contact (no angular contribution for simplicity/stability
        // of current circle-focused demos; can be extended)
        Vec2 rv = b->velocity - a->velocity;
        float vel_n = rv.dot(c.normal);
        if (vel_n > 0.0f) continue; // separating

        float e = c.restitution;
        float inv_mass_sum = a->inv_mass + b->inv_mass;
        if (inv_mass_sum < 1e-12f) continue;

        float j = -(1.0f + e) * vel_n / inv_mass_sum;
        Vec2 impulse = c.normal * j;

        if (!a->is_static) a->velocity -= impulse * a->inv_mass;
        if (!b->is_static) b->velocity += impulse * b->inv_mass;

        // Coulomb friction
        rv = b->velocity - a->velocity;
        Vec2 tangent = rv - c.normal * rv.dot(c.normal);
        float tlen = tangent.length();
        if (tlen > 1e-6f) {
            tangent /= tlen;
            float jt = -rv.dot(tangent) / inv_mass_sum;
            float max_friction = c.friction * j;
            if (jt > max_friction) jt = max_friction;
            else if (jt < -max_friction) jt = -max_friction;
            Vec2 friction_impulse = tangent * jt;
            if (!a->is_static) a->velocity -= friction_impulse * a->inv_mass;
            if (!b->is_static) b->velocity += friction_impulse * b->inv_mass;
        }
    }
}

void World::resolve_positions() {
    const float percent = config_.baumgarte;
    const float slop = config_.slop;
    for (auto& c : contacts_) {
        float inv_sum = c.a->inv_mass + c.b->inv_mass;
        if (inv_sum < 1e-12f) continue;
        float correction_mag = std::max(c.penetration - slop, 0.0f) / inv_sum * percent;
        Vec2 correction = c.normal * correction_mag;
        if (!c.a->is_static) c.a->position -= correction * c.a->inv_mass;
        if (!c.b->is_static) c.b->position += correction * c.b->inv_mass;
    }
}

void World::apply_wall_collisions() {
    const float e = 0.6f;
    for (auto& b : bodies_) {
        if (!b->is_active || b->is_static) continue;
        float r = (b->shape == ShapeType::Circle) ? b->radius
                   : std::max(b->half_w, b->half_h);

        if (b->position.x - r < 0.0f) {
            b->position.x = r;
            if (b->velocity.x < 0.0f) b->velocity.x = -b->velocity.x * e;
        }
        if (b->position.x + r > config_.world_width) {
            b->position.x = config_.world_width - r;
            if (b->velocity.x > 0.0f) b->velocity.x = -b->velocity.x * e;
        }
        if (b->position.y - r < 0.0f) {
            b->position.y = r;
            if (b->velocity.y < 0.0f) b->velocity.y = -b->velocity.y * e;
        }
        if (b->position.y + r > config_.world_height) {
            b->position.y = config_.world_height - r;
            if (b->velocity.y > 0.0f) b->velocity.y = -b->velocity.y * e;
        }
    }
}

EnergyStats World::compute_energy() const {
    EnergyStats s;
    const float g = config_.gravity.y; // assume downward positive for potential
    for (const auto& b : bodies_) {
        if (!b->is_active || b->is_static) continue;
        s.kinetic += b->kinetic_energy();
        // Potential relative to bottom of world
        float h = config_.world_height - b->position.y;
        s.potential += b->mass * g * h * 0.001f; // scaled for readability
    }
    s.total = s.kinetic + s.potential;
    return s;
}

std::vector<std::string> World::available_experiments() const {
    return {
        "Bouncing Balls",
        "Projectile Motion",
        "Pendulum",
        "Double Spring",
        "Elastic Collision Study",
        "Orbital (Central Force)",
        "Newton Cradle Approx",
        "High-Energy Impacts"
    };
}

void World::load_experiment(const std::string& name) {
    clear();
    config_.gravity = {0.0f, 980.0f};
    config_.enable_walls = true;
    config_.air_density = 0.0f;
    config_.time_step = 1.0f / 120.0f;
    config_.velocity_iterations = 12;
    config_.position_iterations = 4;

    if (name == "Bouncing Balls") {
        for (int i = 0; i < 10; ++i) {
            float x = 120.0f + i * 100.0f;
            float rad = 18.0f + (i % 4) * 6.0f;
            Body* b = create_circle(x, 80.0f + (i % 3) * 50.0f, rad, 0.8f + i * 0.15f);
            b->restitution = 0.75f + (i % 3) * 0.08f;
            b->friction = 0.15f;
            b->r = static_cast<uint8_t>(40 + i * 18);
            b->g = static_cast<uint8_t>(140 + (i % 5) * 20);
            b->b = static_cast<uint8_t>(255 - i * 15);
            b->velocity = {(i % 2 == 0 ? 60.0f : -40.0f), 0.0f};
        }
        create_static_box(640, 700, 1280, 40);
    }
    else if (name == "Projectile Motion") {
        create_static_box(640, 700, 1280, 40);
        Body* proj = create_circle(70, 580, 16.0f, 1.0f);
        proj->velocity = {380.0f, -420.0f};
        proj->restitution = 0.35f;
        proj->r = 255; proj->g = 170; proj->b = 40;
        proj->name = "Projectile";
        Body* target = create_static_box(1050, 520, 50, 280);
        target->r = 200; target->g = 60; target->b = 60;
    }
    else if (name == "Pendulum") {
        Body* anchor = create_static_circle(640, 70, 10.0f);
        anchor->r = 180; anchor->g = 180; anchor->b = 190;
        Body* bob = create_circle(640, 380, 28.0f, 2.5f);
        bob->r = 0; bob->g = 210; bob->b = 255;
        bob->restitution = 0.2f;
        create_spring(anchor, bob, 300.0f, 400.0f, 0.8f);
        bob->velocity = {220.0f, 0.0f};
    }
    else if (name == "Double Spring") {
        Body* a = create_circle(380, 280, 22, 1.2f);
        Body* b = create_circle(640, 280, 22, 1.2f);
        Body* c = create_circle(900, 280, 22, 1.2f);
        a->r = 255; a->g = 90; a->b = 90;
        b->r = 90; b->g = 255; b->b = 120;
        c->r = 90; c->g = 140; c->b = 255;
        create_spring(a, b, 220.0f, 90.0f, 1.2f);
        create_spring(b, c, 220.0f, 90.0f, 1.2f);
        a->velocity = {-120, -30};
        c->velocity = {120, 30};
        create_static_box(640, 700, 1280, 40);
    }
    else if (name == "Elastic Collision Study") {
        // Two masses for coefficient-of-restitution study
        Body* heavy = create_circle(300, 400, 40, 4.0f);
        heavy->velocity = {280.0f, 0};
        heavy->restitution = 0.95f;
        heavy->friction = 0.05f;
        heavy->r = 255; heavy->g = 120; heavy->b = 50;
        heavy->name = "m1=4";
        Body* light = create_circle(700, 400, 25, 1.0f);
        light->restitution = 0.95f;
        light->friction = 0.05f;
        light->r = 50; light->g = 200; light->b = 255;
        light->name = "m2=1";
        create_static_box(640, 700, 1280, 40);
        create_static_box(40, 360, 30, 720);
        create_static_box(1240, 360, 30, 720);
    }
    else if (name == "Orbital (Central Force)") {
        config_.gravity = {0, 0};
        config_.enable_walls = false;
        Body* star = create_static_circle(640, 360, 35.0f);
        star->r = 255; star->g = 210; star->b = 40;
        star->name = "Central Mass";
        // Approximate circular orbits via soft springs (true 1/r^2 planned)
        Body* p1 = create_circle(640 + 180, 360, 10, 0.4f);
        p1->velocity = {0, 240};
        p1->r = 100; p1->g = 180; p1->b = 255;
        Body* p2 = create_circle(640 + 280, 360, 16, 0.9f);
        p2->velocity = {0, 185};
        p2->r = 255; p2->g = 140; p2->b = 70;
        create_spring(star, p1, 180.0f, 55.0f, 0.05f);
        create_spring(star, p2, 280.0f, 35.0f, 0.05f);
    }
    else if (name == "Newton Cradle Approx") {
        float y = 320;
        for (int i = 0; i < 5; ++i) {
            float x = 420.0f + i * 52.0f;
            Body* bob = create_circle(x, y, 24, 1.0f);
            bob->restitution = 0.99f;
            bob->friction = 0.01f;
            bob->linear_damping = 0.0005f;
            bob->r = 200; bob->g = 205; bob->b = 220;
            Body* anchor = create_static_circle(x, 70, 5);
            create_spring(anchor, bob, 250.0f, 800.0f, 0.3f);
        }
        // Displace first bob
        for (auto& bb : bodies_) {
            if (!bb->is_static && bb->shape == ShapeType::Circle) {
                bb->position.x -= 90;
                break;
            }
        }
    }
    else if (name == "High-Energy Impacts") {
        for (int i = 0; i < 6; ++i) {
            Body* b = create_circle(150.0f + i * 70, 150, 22 + i * 2, 1.0f + i * 0.3f);
            b->velocity = {450.0f - i * 20, 30.0f};
            b->restitution = 0.85f;
            b->r = 50 + i * 30; b->g = 80; b->b = 255 - i * 30;
        }
        for (int i = 0; i < 4; ++i) {
            Body* b = create_circle(950.0f - i * 60, 480, 30, 2.5f + i);
            b->restitution = 0.6f;
            b->r = 255; b->g = 80 + i * 30; b->b = 40;
        }
        create_static_box(640, 700, 1280, 40);
        create_static_box(30, 360, 40, 720);
        create_static_box(1250, 360, 40, 720);
    }
    else {
        load_experiment("Bouncing Balls");
    }
}

} // namespace physica
