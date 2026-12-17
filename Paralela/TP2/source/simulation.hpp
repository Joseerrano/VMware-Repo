//  Tarea Programada #2: Programación paralela y concurrente
//  ======= N-Body Problem - Interacción de Partículas =======
//  Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967)

#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "particle.hpp"
#include <iostream>
#include <omp.h>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <vector>

#define SPACE_SIZE    10.0
#define FIXED_SPACING  2.0

using namespace std;

void initializeParticles(Particle* particles, int n, bool fixed, int rank);

void evolve(Particle* locals, Particle* remotes, int localSize, int remoteSize);

void merge(Particle* locals, Particle* transformed, int localSize);

// Esta funcion es la que actualiza ya a las particulas (su posicion) en el espacio
void updateProperties(Particle* particles, int n);
void resetForces(Particle* particles, int n);

void writeDataForParaview(vector<double> particles, int iter, int total);

#endif
