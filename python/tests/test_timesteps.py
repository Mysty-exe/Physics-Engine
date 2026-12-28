import sys
import os
import math
import matplotlib.pyplot as plt

sys.path.append(os.path.join(os.path.dirname(__file__), "..", "engine_module"))

from physics_engine import *

def runSimulation(simulation, dt, b1, b2):
    simulation.addBody(b1)
    simulation.addBody(b2)

    compareValue = simulation.computeTotalEnergy();
    for x in range(0, int(1000 / dt)):
        simulation.step(dt)

    result = simulation.computeTotalEnergy() - compareValue

    simulation.clearBodies()

    return result

body1 = Body(10000)
body2 = Body(Vector3(1, 0, 0), 1);
body2.setVelocity(Vector3(0, 1, 0) * (math.sqrt(GravityForce.getG() * body1.getMass()) / body1.getPosition().distanceFrom(body2.getPosition())))

simulation = Simulation()
simulation.addForce(GravityForce())

simulation.setIntegrator(IntegratorType.Explicit)
y1 = runSimulation(simulation, 0.01, body1, body2)
y2 = runSimulation(simulation, 0.05, body1, body2)
y3 = runSimulation(simulation, 0.1, body1, body2)
y4 = runSimulation(simulation, 0.5, body1, body2)
y5 = runSimulation(simulation, 1, body1, body2)
y6 = runSimulation(simulation, 2, body1, body2)
y7 = runSimulation(simulation, 5, body1, body2)
y8 = runSimulation(simulation, 10, body1, body2)
plt.plot([0.01, 0.05, 0.1, 0.5, 1, 2, 5, 10], [y1, y2, y3, y4, y5, y6, y7, y8], color="red", label = "Explicit Euler")

plt.title('Energy Drift vs Timestep (Explicit Euler)')
plt.xlabel('Timestep')
plt.ylabel('Energy Drift')
plt.xscale('log')
plt.yscale('log')

plt.show()
