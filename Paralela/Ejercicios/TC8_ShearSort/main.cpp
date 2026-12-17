/*  Trabajo en Clase: Programación en memoria compartida con OpenMP
   Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967) */
#include <stdio.h>
#include <vector>
#include <math.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#ifdef _OPENMP
    #include <omp.h>
#endif

using namespace std;

vector<vector<int>> matriz;


/** 
  * @brief Ordena las columnas en orden ascendente.
  *
  * 
  * @param matriz Referencia de la matriz que se quiere modificar.
  * @param j Posicion de la columna a ordenar.
*/
void sortColumns(vector<vector<int>>& matriz, int j) {
    int filas = matriz.size();
    vector<int> col(filas);

    for (int i = 0; i < filas; i++) {
        col[i] = matriz[i][j];
    }

    sort(col.begin(), col.end());

    for (int i = 0; i < filas; i++){
        matriz[i][j] = col[i];
    }
}

/** 
  * @brief Realiza el algoritmo de ordenamiento ShearSort.
  *
  * Ordena una matriz cuadrada de M×M elementos en patrón serpiente
  * (snake order), alternando filas en orden creciente y decreciente.
  * Ejecuta log2(M*M)+1 pasos, cada una ordenando filas y columnas.
  *
  * @param matriz Referencia a la matriz cuadrada que se desea ordenar (in-place).
 */
void shearSort(vector<vector<int>>& matriz) {
    int filas = matriz.size();
    int columnas = matriz[0].size();
    int steps = ceil(log2(filas * columnas)) + 1;

    for (int i = 0; i < steps; i++) {
        #ifdef _OPENMP
            #pragma omp parallel for schedule(static)
        #endif
        for (int j = 0; j < filas; j++) {
            if (j % 2 == 0)
                sort(matriz[j].begin(), matriz[j].end());
            else
                sort(matriz[j].rbegin(), matriz[j].rend());
        }

        #ifdef _OPENMP
            #pragma omp parallel for schedule(static)
        #endif
        for (int j = 0; j < columnas; j++) {
            sortColumns(matriz, j);
        }
    }
}


/** 
  * @brief Genera una matriz cuadrada de MxM con valores random.
  *
  *
  * @param n Tamano de las filas y columnas.
  * @return  Matriz cuadrada de n×n con los valores generados aleatoriamente.
 */
vector<vector<int>> randomMatrix(int n) {
    vector<vector<int>> mat(n, vector<int>(n));
    srand(42);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            mat[i][j] = rand() % (n * n);
    return mat;
}


/**
 * @brief Lee una matriz cuadrada desde un archivo de texto.
 *
 * @param filename Nombre o ruta del archivo que contiene los datos.
 * @param n        Tamano de la matriz (n×n filas y columnas).
 * @return         Matriz cuadrada de n×n con los valores leidos.
 */
vector<vector<int>> readMatrix(const string& filename, int n) {
    vector<vector<int>> mat(n, vector<int>(n));
    ifstream f(filename.c_str());
    if (!f) {
        fprintf(stderr, "Error: no se puede abrir el archivo '%s'\n", filename.c_str());
        exit(1);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (!(f >> mat[i][j])) {
                fprintf(stderr, "Error: datos insuficientes en '%s'\n", filename.c_str());
                exit(1);
            }
    return mat;
}



/**
 * @brief Imprime una matriz cuadrada de M×M en consola.
 *
 * @param mat Referencia a la matriz que se desea imprimir.
 */
void printMatrix(const vector<vector<int>>& mat) {
    int n = (int)mat.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%6d", mat[i][j]);
        printf("\n");
    }
}


int main(int argc, char* argv[]){
    int N = atoi(argv[1]);

    vector<vector<int>> mat;
    if (argc >= 3) {
        mat = readMatrix(argv[2], N);
        printf("Matriz leida de archivo: %s  (%dx%d)\n", argv[2], N, N);
    } else {
        mat = randomMatrix(N);
        printf("Matriz aleatoria generada: %dx%d\n", N, N);
    }

    #ifdef _OPENMP
        printf("Modo: paralelo  |  Hilos: %d\n", omp_get_max_threads());
    #else
        printf("Modo: secuencial\n");
    #endif

    printf("\nMatriz original:\n");
    //printMatrix(mat);

    auto t0 = chrono::high_resolution_clock::now();
    shearSort(mat);
    auto t1 = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double>(t1 - t0).count();

    printf("\nMatriz ordenada:\n");
    //printMatrix(mat);

    printf("\nN=%-6d  Tiempo: %.6f s  \n",N, elapsed);

    return 0;

}
