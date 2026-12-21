# Physics Engine Overview

PHYSICA implements a straightforward 2D impulse-based rigid-body engine suitable for interactive educational simulations.

## Bodies

Each `Body` stores:
- Position, velocity, angle, angular velocity
- Mass, inverse mass, inertia, inverse inertia
- Shape (circle or axis-aligned box)
- Material: restitution, friction, damping
- Static flag (infinite mass)

## Numerical Integration

Semi-implicit (symplectic) Euler:

\[
\mathbf{v}_{n+1} = \mathbf{v}_n + \mathbf{a}_n \Delta t
\]
\[
\mathbf{x}_{n+1} = \mathbf{x}_n + \mathbf{v}_{n+1} \Delta t
\]

Gravity is applied as a force each step: \(\mathbf{F}_g = m \mathbf{g}\).

## Collision Detection

- Circle–circle: distance test against sum of radii.
- Circle–AABB: closest-point on box to circle centre, then distance test.

No continuous collision detection (CCD) is present in v0.1.0; high-speed tunneling can occur.

## Collision Response

Sequential impulse method:

1. Compute relative velocity along contact normal.
2. If separating, skip.
3. Apply impulse \( j = -\frac{(1+e)(\mathbf{v}_\text{rel}\cdot\mathbf{n})}{1/m_a + 1/m_b} \).
4. Apply friction impulse (Coulomb model, approximate).
5. Position correction (Baumgarte-style) to resolve penetration.

## Springs

Hookean spring with damping:

\[
\mathbf{F} = -k (|\mathbf{d}| - L_0) \hat{\mathbf{d}} - c (\mathbf{v}_\text{rel}\cdot\hat{\mathbf{d}}) \hat{\mathbf{d}}
\]

## Theoretical vs Numerical

Ideal Newtonian equations are continuous. PHYSICA approximates them with discrete time steps and iterative constraint solvers. Energy is not perfectly conserved; restitution < 1 and damping intentionally dissipate energy for visual stability.

See the Technical Documentation PDF for further equations and diagrams.
