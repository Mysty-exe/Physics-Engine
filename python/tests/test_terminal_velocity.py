import sys
import os
import math
import matplotlib.pyplot as plt

sys.path.append(os.path.join(os.path.dirname(__file__), "..", "engine_module"))

from physics_engine import *

def runSimulation(simulation, b1):
    simulation.addBody(b1)

    x = []
    y = []
    for i in range(0, 1000):
        if i % 10 == 0:
            x.append(i / 100);
            y.append(simulation.getBody(0).getVelocity().getMagnitude());
        simulation.step(0.01)

    simulation.clearBodies()

    return x, y

body1 = Body(50)
v_terminal = math.sqrt(body1.getMass() * UniformGravityForce.getAcceleration() / 1)

simulation = Simulation()
simulation.addForce(UniformGravityForce())
simulation.addForce(DragForce(0.1))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

simulation.setIntegrator(IntegratorType.RK4)
timeX, velocityY = runSimulation(simulation, body1)
ax1.plot(timeX, velocityY, color="red")

ax1.set_title('Terminal Velocity - Velocity vs Time')
ax1.set_xlabel('Time')
ax1.set_ylabel('Velocity')
ax1.axhline(v_terminal, color="black", linestyle="--", label=f"Analytical Terminal Velocity ≈ {v_terminal:.2f}")
ax1.legend()

dragConstant = 0
dragConstantX = []
velY = []
for i in range(100):
    simulation.resetSimulation()
    simulation.addForce(UniformGravityForce())
    simulation.addForce(DragForce(dragConstant))

    timeX, velocityY = runSimulation(simulation, body1)
    dragConstantX.append(dragConstant)
    velY.append(velocityY[-1])
    dragConstant += 0.1

ax2.plot(dragConstantX, velY, color="red")
ax2.set_title('Terminal Velocity - Velocity vs Drag Constant')
ax2.set_xlabel('Drag Constant')
ax2.set_ylabel('~ Terminal Velocity')

fig.tight_layout()
plt.show()
