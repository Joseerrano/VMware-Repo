//  Tarea Programada #2: Programación paralela y concurrente
//  ======= N-Body Problem - Interacción de Partículas =======
//  Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967)

#ifndef PARTICLE_HPP
#define PARTICLE_HPP

struct Particle {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double fx, fy, fz;
    double mass;
};

#endif