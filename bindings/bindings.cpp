#include <iostream>
#include <sstream>
#include <string>
#include <pybind11/pybind11.h>
#include <pybind11/operators.h>
#include <math/Vector3.h>
#include <engine/force_generator.h>
#include <engine/force_generators/gravity_force.h>
#include <engine/force_generators/drag_Force.h>
#include <engine/force_generators/spring_force.h>
#include <engine/simulation.h>
#include <engine/body.h>

namespace py = pybind11;

PYBIND11_MODULE(physics_engine, m, py::mod_gil_not_used())
{
    py::class_<Vector3>(m, "Vector3")
        .def(py::init<>())
        .def(py::init<double>())
        .def(py::init<double, double>())
        .def(py::init<double, double, double>())
        .def("getX", &Vector3::getX)
        .def("getY", &Vector3::getY)
        .def("getZ", &Vector3::getZ)
        .def("setX", &Vector3::setX)
        .def("setY", &Vector3::setY)
        .def("setZ", &Vector3::setZ)
        .def("setVector", &Vector3::setVector)
        .def("dot", &Vector3::dot)
        .def("cross", &Vector3::cross)
        .def("getMagnitude", &Vector3::getMagnitude)
        .def("getMagnitudeSqrd", &Vector3::getMagnitudeSqrd)
        .def("normalize", &Vector3::normalize)
        .def("normalized", &Vector3::normalized)
        .def("distanceFrom", &Vector3::distanceFrom)
        .def(py::self + py::self)
        .def(py::self - py::self)
        .def(py::self += py::self)
        .def(py::self -= py::self)
        .def(py::self * double())
        .def(py::self / double())
        .def(py::self *= double())
        .def(py::self /= double())
        .def(py::self == py::self)
        .def(py::self != py::self)
        .def("__repr__", [](const Vector3 &v)
             {
            std::ostringstream oss;
            oss << v;
            return oss.str(); });

    m.def("is_close", py::overload_cast<const Vector3 &, const Vector3 &, double>(&is_close), py::arg("lhs"), py::arg("rhs"), py::arg("epsilon") = 1e-9);

    py::class_<Body>(m, "Body")
        .def(py::init<>())
        .def(py::init<double>())
        .def(py::init<Vector3, double>())
        .def(py::init<Vector3, Vector3, double>())
        .def("getPosition", &Body::getPosition)
        .def("getVelocity", &Body::getVelocity)
        .def("getMass", &Body::getMass)
        .def("getInverseMass", &Body::getInverseMass)
        .def("getForceAccumulation", &Body::getForceAccumulation)
        .def("getPreviousAcceleration", &Body::getPreviousAcceleration)
        .def("getKineticEnergy", &Body::getKineticEnergy)
        .def("getDistance", &Body::getDistance)
        .def("setPosition", &Body::setPosition)
        .def("setVelocity", &Body::setVelocity)
        .def("setMass", &Body::setMass)
        .def("addPosition", &Body::addPosition)
        .def("addVelocity", &Body::addVelocity)
        .def("setPreviousAcceleration", &Body::setPreviousAcceleration)
        .def("applyForce", &Body::applyForce)
        .def("clearForces", &Body::clearForces);

    py::class_<ForceGenerator, std::shared_ptr<ForceGenerator>>(m, "ForceGenerator");

    py::class_<GravityForce, ForceGenerator, std::shared_ptr<GravityForce>>(m, "GravityForce")
        .def(py::init<>())
        .def_static("getG", &GravityForce::getG)
        .def("apply", &GravityForce::apply);

    py::class_<UniformGravityForce, ForceGenerator, std::shared_ptr<UniformGravityForce>>(m, "UniformGravityForce")
        .def(py::init<>())
        .def_static("getAcceleration", &UniformGravityForce::getAcceleration)
        .def("apply", &UniformGravityForce::apply);

    py::class_<DragForce, ForceGenerator, std::shared_ptr<DragForce>>(m, "DragForce")
        .def(py::init<double>())
        .def("apply", &DragForce::apply);

    py::class_<SpringForce, ForceGenerator, std::shared_ptr<SpringForce>>(m, "SpringForce")
        .def(py::init<int, int, double, double, double>(), py::arg("firstBody"), py::arg("secondBody"), py::arg("stiffness"), py::arg("restLength"), py::arg("damping") = 0)
        .def("apply", &SpringForce::apply);

    py::enum_<IntegratorType>(m, "IntegratorType")
        .value("Explicit", IntegratorType::Explicit)
        .value("Symplectic", IntegratorType::Symplectic)
        .value("Velocity", IntegratorType::Velocity)
        .value("RK4", IntegratorType::RK4)
        .export_values();

    py::class_<Simulation>(m, "Simulation")
        .def(py::init<>())
        .def("setIntegrator", &Simulation::setIntegrator)
        .def("addBody", &Simulation::addBody)
        .def("clearBodies", &Simulation::clearBodies)
        .def("addForce", &Simulation::addForce)
        .def("clearForces", &Simulation::clearForces)
        .def("step", &Simulation::step)
        .def("computeKineticEnergy", &Simulation::computeKineticEnergy)
        .def("computePotentialEnergy", &Simulation::computePotentialEnergy)
        .def("computeTotalEnergy", &Simulation::computeTotalEnergy)
        .def("getBodies", &Simulation::getBodies)
        .def("getBody", &Simulation::getBody)
        .def("resetSimulation", &Simulation::resetSimulation);
}
