import sys
import os
import math
import matplotlib.pyplot as plt

sys.path.append(os.path.join(os.path.dirname(__file__), "..", "engine_module"))

from physics_engine import *

def runSimulation(simulation, b1, b2):
    simulation.addBody(b1)
    simulation.addBody(b2)

    x = []
    y = []
    for i in range(0, 100000):
        if i % 10 == 0:
            x.append(simulation.getBody(1).getPosition().getX());
            y.append(simulation.getBody(1).getPosition().getY());
        simulation.step(1)

    simulation.clearBodies()

    return x, y

body1 = Body(10000)
body2 = Body(Vector3(1, 0, 0), 1);
body2.setVelocity(Vector3(0, 1, 0) * (math.sqrt(GravityForce.getG() * body1.getMass()) / body1.getPosition().distanceFrom(body2.getPosition())))
# print("Period: ", 2 * math.pi * math.sqrt(pow(body1.getPosition().distanceFrom(body2.getPosition()), 3) / (GravityForce.getG() * body1.getMass())))

simulation = Simulation()
simulation.addForce(GravityForce())

fig, axes = plt.subplots(2, 2, figsize=(10, 5))
ax1, ax2, ax3, ax4 = axes.ravel()

simulation.setIntegrator(IntegratorType.Explicit)
explicitX, explicitY = runSimulation(simulation, body1, body2)
ax1.plot(explicitX, explicitY, color="red", label = "Explicit Euler")

simulation.setIntegrator(IntegratorType.Symplectic)
symplecticX, symplecticY = runSimulation(simulation, body1, body2)
ax2.plot(symplecticX, symplecticY, color="green", label = "Symplectic Euler")

simulation.setIntegrator(IntegratorType.Velocity)
velocityX, velocityY = runSimulation(simulation, body1, body2)
ax3.plot(velocityX, velocityY, color="blue", label = "Velocity Verlet")

simulation.setIntegrator(IntegratorType.RK4)
rk4X, rk4Y = runSimulation(simulation, body1, body2)
ax4.plot(rk4X, rk4Y, color="purple", label = "Fourth-Order Runge-Kutta")

ax1.set_title('Explicit Euler')
ax2.set_title('Symplectic Euler')
ax3.set_title('Velocity Verlet')
ax4.set_title('RK4')

ax1.set_xlabel('X Orbit')
ax2.set_xlabel('X Orbit')
ax3.set_xlabel('X Orbit')
ax4.set_xlabel('X Orbit')

ax1.set_ylabel('Y Orbit')
ax2.set_ylabel('Y Orbit')
ax3.set_ylabel('Y Orbit')
ax4.set_ylabel('Y Orbit')

ax1.set_aspect('equal')
ax2.set_aspect('equal')
ax3.set_aspect('equal')
ax4.set_aspect('equal')

fig.tight_layout()
plt.show()
