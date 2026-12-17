//  Tarea Programada #2: Programación paralela y concurrente
//  ======= N-Body Problem - Interacción de Partículas =======
//  Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967)

#include "simulation.hpp"

void initializeParticles(Particle* particles, int n, bool fixed, int rank) {
    if (!fixed) srand(time(nullptr) + rank);

    for (int i = 0; i < n; i++) {
        // Posiciones arbitrarias
        if (fixed) {
	        double base = (rank * n + i + 1) * FIXED_SPACING;
            particles[i].x = base;
            particles[i].y = base;
            particles[i].z = base;
        } // Posiciones aleatorias
        else {
            particles[i].x = SPACE_SIZE * static_cast<double>(rand()) / RAND_MAX;
            particles[i].y = SPACE_SIZE * static_cast<double>(rand()) / RAND_MAX;
            particles[i].z = SPACE_SIZE * static_cast<double>(rand()) / RAND_MAX;
        }
        // Masa
        particles[i].mass = 4.0;
        // Fuerzas
        particles[i].fx = 0.0;
        particles[i].fy = 0.0;
        particles[i].fz = 0.0;
        // Aceleración
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
        // Velocidad
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }    
}

/* Segun lo que entendi, este metodo junta las particulas quietas del procesador 
con las mismas particulas moviles entre el anillo de procesadores, tenemos entonces 
dos versiones de particulas en el procesador (las og y las que viajaron) y pues 
tenemos que juntarlas o acumularlas */

// Acumula las fuerzas (?)
void merge(Particle* locals, Particle* transformed, int localSize) {
    for (int i = 0; i < localSize; i++) {
        // Merge de fuerzas
        locals[i].fx += transformed[i].fx;
        locals[i].fy += transformed[i].fy;
        locals[i].fz += transformed[i].fz;
    }
}

//Evolve solo actualiza fuerzas (?)
void evolve(Particle* locals, Particle* remotes, int localSize, int remoteSize) {

    const double A = 2.0;
    const double B = 1.0;

    bool self = (locals == remotes);
    
    int threads;
    static vector<vector<Particle>> private_forces;
    
    #pragma omp parallel 
    {
        int thread_ID = omp_get_thread_num();
        
        #pragma omp single
        {
            threads = omp_get_num_threads();
            private_forces.assign(threads, vector<Particle>(remoteSize));
        }

        #pragma omp for schedule(dynamic)
        for (int i = 0; i < localSize; i++) {

            // Determina como inicializar el segundo ciclo
            int j_condition = self ? i + 1 : 0;
            for (int j = j_condition; j < remoteSize; j++) {

                double rx = locals[i].x - remotes[j].x;
                double ry = locals[i].y - remotes[j].y;
                double rz = locals[i].z - remotes[j].z;

                double r2 = rx * rx + ry * ry + rz * rz;
                if (r2 == 0.0) continue;

                double r = sqrt(r2); 
                double r6 = r2 * r2 * r2;
                double r12 = r6 * r6;

                double f = (B / r12) - (A / r6);
                double fx = (f * rx) / r;
                double fy = (f * ry) / r;
                double fz = (f * rz) / r;

                locals[i].fx += fx;
                locals[i].fy += fy;
                locals[i].fz += fz;

                private_forces[thread_ID][j].fx -= fx;
                private_forces[thread_ID][j].fy -= fy;
                private_forces[thread_ID][j].fz -= fz;

                if (self) {
                    locals[j].fx -= fx;
                    locals[j].fy -= fy;
                    locals[j].fz -= fz;
                }
            }
        }
    }

    // Fusion de las fuerza locales a las fuerzas remotas
    // Aca habia un race condition, al NO ser paralelo pues esto se soluciona
    for (int i = 0; i < remoteSize; i++) {
        for (int j = 0; j < omp_get_max_threads(); j++) {
            remotes[i].fx += private_forces[j][i].fx;
            remotes[i].fy += private_forces[j][i].fy;
            remotes[i].fz += private_forces[j][i].fz;
        }
    }
}


// Esta funcion es la que actualiza ya a las particulas (su posicion, velocidad y aceleracion) en el espacio
/* Se llama al puro final de la iteracion para que la nueva fuerza calculada influya sobre las demas 
   propiedades de la particula */
void updateProperties(Particle* particles, int n) {
    const double delta = 0.1;
    for (int i = 0; i < n; i++) {
        // Calculo y actualizacion de la nueva aceleracion
        particles[i].ax = particles[i].fx / particles[i].mass;
        particles[i].ay = particles[i].fy / particles[i].mass;
        particles[i].az = particles[i].fz / particles[i].mass;
        // Calculo y actualizacion de la nueva velocidad
        particles[i].vx += particles[i].ax * delta;
        particles[i].vy += particles[i].ay * delta;
        particles[i].vz += particles[i].az * delta;
        // Calculo y actualizacion de las nuevas coordenadas (x, y, z)
        particles[i].x += particles[i].vx * delta;
        particles[i].y += particles[i].vy * delta;
        particles[i].z += particles[i].vz * delta;
    }   
}

void resetForces(Particle* particles, int n) {
    for (int i = 0; i < n; i++) {
        particles[i].fx = 0.0;
        particles[i].fy = 0.0;
        particles[i].fz = 0.0;
    }
}

void writeDataForParaview(vector<double> particles, int iter, int total) {
    int numParticles = total / 3;

    ostringstream nombre;
    nombre << "paraview_archives/particles_" << setw(6) << setfill('0') << (iter + 1) * 100 << ".vtk";

    ofstream archivo(nombre.str());
    if (!archivo.is_open()) {
        cerr << "ERROR: No se pudo crear el archivo " << nombre.str() << "\n";
        return;
    }

    // Configuración del archivo
    archivo << "# vtk DataFile Version 3.0" << "\n";
    archivo << "Particles en la iteracion " << iter << "\n";
    archivo << "ASCII\n";
    archivo << "DATASET POLYDATA" << "\n";

    // Configuración de información de los puntos de las particulas
    archivo << "POINTS " << numParticles << " double\n";
    #pragma omp parallel for
    for (int i = 0; i < total; i += 3) {
        archivo << particles[iter*i] << " " << particles[iter*i+1] << " " << particles[iter*i+2] << "\n";
    }

    // Paraview los visualiza como puntos independientes
    archivo << "VERTICES " << numParticles << " " << 2 * numParticles << "\n";
    #pragma omp parallel for
    for (int i = 0; i < numParticles; i++) {
        archivo << "1 " << i << "\n";
    }

    archivo.close();
}
