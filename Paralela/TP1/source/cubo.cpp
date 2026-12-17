/* Tarea Programada #2: Programación paralela y concurrente
   -- Simulación 3D de la propagación de calor en un cubo --
   Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967) */

#include "cubo.hpp"

/* Creación en memoria de un cubo 3D almacenado en un arreglo. */
double* malloc_3D_array(int N) {
    double* array = (double*) malloc(N*N*N * sizeof(double));
    
    if (array == NULL) {  // Revisión de punteros nulos
        std::cerr << "\nERROR 1: Allocating memory at allocate_3Darray() unsuccesful\n";
        exit(EXIT_FAILURE);
    }

    return array;
}

/* Creación en memoria de una matriz que almacena los estados del cubo. */
double** malloc_matrix(int N) {
    double** matrix = (double**) malloc(NUM_ARCHIVES * sizeof(double*));  
    
    if (matrix == NULL) {  // Revisión de punteros nulos en las entradas de la matriz
        std::cerr << "\nERROR 2: Allocating memory at malloc_matrix() unsuccesful\n";
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_ARCHIVES; i++) {
        matrix[i] = (double*) malloc(N*N*N * sizeof(double));
        if (matrix[i] == NULL) {  // Revisión de punteros nulos
            std::cerr << "\nERROR 3: Allocating memory at allocate_3Darray() unsuccesful\n";
            exit(EXIT_FAILURE);
        }
    }

    return matrix;
}

/* Eliminación de una matriz y liberación de la memoria ocupada por esta. */
void free_matrix(double** matrix) {
    for (int i = 0; i < NUM_ARCHIVES; i++)
        free(matrix[i]);
    free(matrix);
}

/* Inicialización de cada coordenada o punto del cubo. */
void initialize(double* cube_array, int N) {
    // Temperatura promedio de caras externas (una es inicializada en 0.0, no es relevante)
    double avg_temp = 5 * 100.0 / 6.0;
    // Iteración sobre los ejes del cubo para hallar todas las coordenadas (x, y, z)
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            for (int x = 0; x < N; x++) {
                int i = z*N*N + y*N + x;
                // Caso #1: Cara inferior, inicializada en 0.0
                if (y == 0) 
                    cube_array[i] = 0.0;
                // Caso #2: Caras laterales/superior, inicializadas en 100.0
                else if (x == 0 || x == N - 1 || y == N - 1 || z == 0 || z == N - 1)
                    cube_array[i] = 100.0;
                // Caso #3: Puntos internos, inicializados con la temperatura promedio
                else
                    cube_array[i] = avg_temp;
            }
        }
    }
}

/* Propagación de calor con el método stencil de 6 vecinos. */
void stencil_calculation(double* array_old, double* array_new, int N) {
    const double div = 1.0/6.0;
    // Solo son modificados los PUNTOS INTERIORES, por lo tanto va de [i...N-1] para no tocar la superficie
    #pragma omp parallel for schedule(static)
    for (int z = 1; z < N - 1; z++) {
        int z1 = (z-1)*N*N;
        int z2 = (z+1)*N*N;
        int z3 = z*N*N;
        for (int y = 1; y < N - 1; y++) {
            int y1 =  (y - 1)*N;
            int y2 = (y + 1) * N;
            int y3 = y*N;
            for (int x = 1; x < N - 1; x++) {
                int idx = z3 + y3 + x;
                array_new[idx] =                // Punto (x, y, z) = Promedio de los vecinos
                   (array_old[z1 + y3 + x] +        // Vecino trasero:   (x, y, z - 1)
                    array_old[z2 + y3 + x] +        // Vecino delantero: (x, y, z + 1)
                    array_old[z3 + y1 + x] +        // Vecino abajo:     (x, y - 1, z)
                    array_old[z3 + y2 + x] +        // Vecino arriba:    (x, y + 1, z)
                    array_old[z3 + y3 + (x-1)] +        // Vecino izquierdo: (x - 1, y, z)
                    array_old[z3 + y3 + (x+1)]) * div;  // Vecino derecho:   (x + 1, y, z)
            }
        }
    }
}

/* Método principal que ejecuta la propagación de calor en el cubo. */
void simulation (double* array_old, double* array_new, double** paraview_data, int N) {
    int index_for_paraview = 0;
    for (int i = 0; i < NUM_STEPS; i++) {
        stencil_calculation(array_old, array_new, N);

        // Swap de direcciones de memoria para actualizar el cubo (array_old)
        double* temp = array_old;
        array_old = array_new;
        array_new = temp;

        // Crea el archivo .vtk cada 50 iteraciones y al final
        if (i % SAVE_STATE_EVERY == 0 || i == NUM_STEPS-1) {
            std::memcpy(
                paraview_data[index_for_paraview++],  // Fila de la matriz en donde guardar
                array_old, N*N*N*sizeof(double)       // Contenido (y tamaño del arreglo) a copiar
            );
        }
    }
}

/* Escritura de archivos (.vtk) para Paraview sobre los estados del cubo. */
void write_data_for_paraview(double** cube_info, int N) {
    #pragma omp parallel for
    for (int i = 0; i < NUM_ARCHIVES; i++) {
        // Ruta de los archivos
        std::stringstream nombre;
        nombre << "Paraview_archives/estado_" << std::setw(3) << std::setfill('0') << i << ".vtk";
        std::ofstream archivo(nombre.str());
    
        // Configuración del archivo y dimensiones del cubo
        archivo << "# vtk DataFile Version 3.0" << "\n";
        archivo << "Heat cube" << "\n";
        archivo << "ASCII" << "\n";
        archivo << "DATASET STRUCTURED_POINTS" << "\n";
        archivo << "DIMENSIONS " << N << " " << N << " " << N << "\n";
        archivo << "ORIGIN 0 0 0" << "\n";
        archivo << "SPACING 1 1 1" << "\n";
    
        // Configuración de información de los puntos del cubo
        archivo << "\nPOINT_DATA " << N*N*N << "\n";
        archivo << "SCALARS " << "temperatura float" << "\n";
        archivo << "LOOKUP_TABLE " << "default" << "\n";

        for (int z = 0; z < N; z++) {
            for (int y = 0; y < N; y++) {
                for (int x = 0; x < N; x++) {
                    archivo << cube_info[i][z*N*N + y*N + x] << "\n";
                }
            }
        }
    }
}
