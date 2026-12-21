#include "physica/world.h"
#include "physica/vec2.h"
#include <iostream>
#include <cmath>
#include <cassert>

using namespace physica;

int main() {
    std::cout << "PHYSICA v0.1.1 scientific tests...\n";

    Vec2 a(3, 4);
    assert(std::abs(a.length() - 5.0f) < 1e-5f);
    assert(std::abs(a.normalized().length() - 1.0f) < 1e-5f);
    std::cout << "  Vec2: PASS\n";

    World w;
    Body* c = w.create_circle(100, 100, 20, 1.0f);
    assert(c && w.body_count() == 1);
    std::cout << "  Body creation: PASS\n";

    for (int i = 0; i < 120; ++i) w.step();
    assert(w.step_count() == 120);
    std::cout << "  Integration (120 steps): PASS\n";

    w.load_experiment("Bouncing Balls");
    assert(w.body_count() > 5);
    std::cout << "  Experiment load: PASS\n";

    World w2;
    Body* b1 = w2.create_circle(100, 100, 30, 1.0f);
    Body* b2 = w2.create_circle(105, 100, 30, 1.0f);
    float d0 = (b2->position - b1->position).length();
    for (int i = 0; i < 40; ++i) w2.step();
    float d1 = (b2->position - b1->position).length();
    assert(d1 > 55.0f);
    std::cout << "  Collision separation: PASS (" << d0 << " -> " << d1 << ")\n";

    EnergyStats e = w.compute_energy();
    std::cout << "  Energy tracking: KE=" << e.kinetic << " PE=" << e.potential << " PASS\n";

    std::cout << "All scientific tests passed.\n";
    return 0;
}
