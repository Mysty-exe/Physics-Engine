import sys
import os
import math
import matplotlib.pyplot as plt

sys.path.append(os.path.join(os.path.dirname(__file__), "..", "engine_module"))

from physics_engine import *

def runSimulation(simulation, b1, b2):
    simulation.addBody(b1)
    simulation.addBody(b2)

    compareValue = simulation.computeTotalEnergy();
    time = []
    energy = []
    for x in range(0, 100000):
        if x % 10 == 0:
            time.append(x / 10)
            energy.append((simulation.computeTotalEnergy() - compareValue) / abs(compareValue))
        simulation.step(0.1)

    simulation.clearBodies()

    return time, energy

body1 = Body(10000)
body2 = Body(Vector3(1, 0, 0), 1);
body2.setVelocity(Vector3(0, 1, 0) * (math.sqrt(GravityForce.getG() * body1.getMass()) / body1.getPosition().distanceFrom(body2.getPosition())))
# print("Period: ", 2 * math.pi * math.sqrt(pow(body1.getPosition().distanceFrom(body2.getPosition()), 3) / (GravityForce.getG() * body1.getMass())))

simulation = Simulation()
simulation.addForce(GravityForce())

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))
fig2, axes = plt.subplots(2, 2, figsize=(10, 5))
ax3, ax4, ax5, ax6 = axes.ravel()

simulation.setIntegrator(IntegratorType.Explicit)
explicitX, explicitY = runSimulation(simulation, body1, body2)
ax1.plot(explicitX, explicitY, color="red", label = "Explicit Euler")

simulation.setIntegrator(IntegratorType.Symplectic)
symplecticX, symplecticY = runSimulation(simulation, body1, body2)
ax1.plot(symplecticX, symplecticY, color="green", label = "Symplectic Euler")
ax2.plot(symplecticX, symplecticY, color="green", label = "Symplectic Euler")

simulation.setIntegrator(IntegratorType.Velocity)
velocityX, velocityY = runSimulation(simulation, body1, body2)
ax1.plot(velocityX, velocityY, color="blue", label = "Velocity Verlet")
ax2.plot(velocityX,velocityY, color="blue", label = "Velocity Verlet")

simulation.setIntegrator(IntegratorType.RK4)
rk4X, rk4Y = runSimulation(simulation, body1, body2)
ax1.plot(rk4X, rk4Y, color="purple", label = "Fourth-Order Runge-Kutta")
ax2.plot(rk4X, rk4Y, color="purple", label = "Fourth-Order Runge-Kutta")

ax1.set_title("All Integrators")
ax2.set_title("Symplectic Euler, Verlet, RK4 (zoomed)")

ax1.set_xlabel('Time')
ax2.set_xlabel('Time')
ax1.set_ylabel('△ in Energy')
ax2.set_ylabel('△ in Energy')

ax1.legend()
ax2.legend()

ax1.set_yscale('symlog')
ax2.set_yscale('symlog')

ax3.plot(explicitX, explicitY)
ax3.set_title("Explicit Euler")
ax3.set_xlabel("Time")
ax3.set_ylabel("△ in Energy")

ax4.plot(symplecticX, symplecticY)
ax4.set_title("Symplectic Euler")
ax4.set_xlabel("Time")
ax4.set_ylabel("△ in Energy")

ax5.plot(velocityX, velocityY)
ax5.set_title("Velocity Verlet")
ax5.set_xlabel("Time")
ax5.set_ylabel("△ in Energy")

ax6.plot(rk4X, rk4Y)
ax6.set_title("Fourth-Order Runge-Kutta")
ax6.set_xlabel("Time")
ax6.set_ylabel("△ in Energy")

fig.tight_layout()
fig2.tight_layout()
plt.show()
