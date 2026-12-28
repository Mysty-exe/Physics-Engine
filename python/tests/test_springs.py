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
    for i in range(0, 1000):
        x.append(i / 10);
        y.append(simulation.getBody(1).getPosition().getY());
        simulation.step(0.1)

    return x, y

body1 = Body(0)
body2 = Body(Vector3(0, -1, 0), 1)

simulation = Simulation()
simulation.addForce(UniformGravityForce())
simulation.addForce(SpringForce(0, 1, 0.1, 100, 0.1))
simulation.setIntegrator(IntegratorType.RK4)

timeX, positionY = runSimulation(simulation, body1, body2)
plt.plot(timeX, positionY, color="red")

plt.title('Spring Force - Position vs Time')
plt.xlabel('Time')
plt.ylabel('Position (y)')

plt.tight_layout()
plt.show()
