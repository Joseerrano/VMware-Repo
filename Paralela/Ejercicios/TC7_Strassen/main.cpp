#include <iostream>
#include <fstream>
#include <vector>
#ifdef _OPENMP
    #include <omp.h>
#endif
#include <iomanip>
#include <chrono>

using namespace std;
using matrix = vector<vector<int>>;

// Crea una matriz -> Version 2.0 con vector
matrix mallocMatrix(int n) {
    return matrix(n, vector<int>(n, 0));
}

// Imprime la matriz
void print_matrix(const matrix& M, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << setw(5) << M[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void sum (matrix& C, const matrix& A, const matrix& B, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = (A[i][j] + B[i][j]); 
        }
    }
}

void subMul (matrix& C, const matrix& A, const matrix& B, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k =0; k < N; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum; 
        }
    }
}

void sub (matrix& C, const matrix& A, const matrix& B, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = (A[i][j] - B[i][j]); 
        }
    }
}

void strassen (const matrix& A, const matrix& B, matrix& C, int N) {

    // Caso base (matrices peques)
    if (N <= 128) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }
    int k = N / 2;

    matrix A11 = mallocMatrix(k);
    matrix A12 = mallocMatrix(k);
    matrix A21 = mallocMatrix(k);
    matrix A22 = mallocMatrix(k);

    matrix B11 = mallocMatrix(k);
    matrix B12 = mallocMatrix(k);
    matrix B21 = mallocMatrix(k);
    matrix B22 = mallocMatrix(k);

    matrix M1 = mallocMatrix(k);
    matrix M2 = mallocMatrix(k);
    matrix M3 = mallocMatrix(k);
    matrix M4 = mallocMatrix(k);
    matrix M5 = mallocMatrix(k);
    matrix M6 = mallocMatrix(k);
    matrix M7 = mallocMatrix(k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];         A12[i][j] = A[i][j+k];
            A21[i][j] = A[i+k][j];       A22[i][j] = A[i+k][j+k];
            B11[i][j] = B[i][j];         B12[i][j] = B[i][j+k];
            B21[i][j] = B[i+k][j];       B22[i][j] = B[i+k][j+k];
        }
    }

        //M1 =(A11 +A22)(B11 +B22)
        #pragma omp task shared (M1, A11, A22, B11, B22)
        {
            matrix a = mallocMatrix(k);
            matrix b = mallocMatrix(k);
            sum(a, A11, A22, k);
            sum(b, B11, B22, k);
            strassen(a, b, M1, k);
        }
        
        //M2 =(A21 +A22)(B11)
        #pragma omp task shared (M2, A21, A22, B11) 
        {
            matrix a = mallocMatrix(k);
            sum(a, A21, A22, k);
            strassen(a, B11, M2, k);
        }

        //M3 =(A11)(B12 −B22)
        #pragma omp task shared (M3, A11, B12, B22) 
        {
            matrix b = mallocMatrix(k);
            sub(b, B12, B22, k);
            strassen(A11, b, M3, k);
        }


        //M4 =(A22)(B21 −B11)
        #pragma omp task shared (M4, A22, B21, B11) 
        {
            matrix b = mallocMatrix(k);
            sub(b, B21, B11, k);
            strassen(A22, b, M4, k);
        }

        //M5 =(A11 +A12)(B22)
        #pragma omp task shared (M5, A11, A12, B22) 
        {
            matrix a = mallocMatrix(k);
            sum(a, A11, A12, k);
            strassen(a, B22, M5, k);
        }

        //M6 =(A21 −A11)(B11 +B12)
        #pragma omp task shared (M6, A11, A21, B11, B12) 
        {
            matrix a = mallocMatrix(k);
            matrix b = mallocMatrix(k);
            sub(a, A21, A11, k);
            sum(b, B11, B12, k);
            strassen(a, b, M6, k);
        }

        //M7 =(A12 −A22)(B21 +B22)
        #pragma omp task shared (M7, A12, A22, B21, B22) 
        {
            matrix a = mallocMatrix(k);
            matrix b = mallocMatrix(k);
            sub(a, A12, A22, k);
            sum(b, B21, B22, k);
            strassen(a, b, M7, k);
        }

    //espera a que TODAS las secciones esten listas (M1..M7)
    #pragma omp taskwait 

    matrix C11 = mallocMatrix(k);
    matrix C12 = mallocMatrix(k);
    matrix C21 = mallocMatrix(k);
    matrix C22 = mallocMatrix(k);


    // C11 = M1 + M4 - M5 + M7
    matrix t1 = mallocMatrix(k);
    matrix t2 = mallocMatrix(k);
    sum(t1, M1, M4, k);
    sub(t2, t1, M5, k);
    sum(C11, t2, M7, k);

    // C12 = M3 + M5
    sum(C12, M3, M5, k);

    // C21 = M2 + M4
    sum(C21, M2, M4, k);

    // C22 = M1 - M2 + M3 + M6
    matrix t3 = mallocMatrix(k);  
    matrix t4 = mallocMatrix(k);
    sub(t3, M1, M2, k);
    sum(t4, t3, M3, k);
    sum(C22, t4, M6, k);

    //Ensamblar
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++) {
            C[i][j]     = C11[i][j];
            C[i][j+k]   = C12[i][j];
            C[i+k][j]   = C21[i][j];
            C[i+k][j+k] = C22[i][j];
        }
}

// Revisa por medio de una mascara binaria si un numero es potencia de 2 
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

matrix create_random_matrix(int size) {
    // Encuentra la potencia de 2 mas cercana a N
    int closestPowerOf2 = 2;
    if (isPowerOfTwo(size)) {
        closestPowerOf2 = size;
    } else {
        while (closestPowerOf2 < size)
            closestPowerOf2 *= 2;
    }
    // Creacion de la matriz con la potencia de 2
    matrix matrix(closestPowerOf2, vector<int>(closestPowerOf2));
    // Llenado de valores
    for (int i = 0; i < closestPowerOf2; i++) {
        for (int j = 0; j < closestPowerOf2; j++) {
            // Llenado de valores reales (se extiende hasta NxN el llenado)
            if (i < size && j < size)
                matrix[i][j] = rand() % 101;  // Valores de 0 a 100
            // Llenado de 0 (el resto no abarcado por NxN)
            else 
                matrix[i][j] = 0;
        }
    }
    return matrix;
}

matrix read_matrix(const string& filename, int N) {
    ifstream file(filename);

    matrix M(N, vector<int>(N));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            file >> M[i][j];
        }
    }

    file.close();
    return M;
}

int main(int argc, char* argv[]) {
    chrono::time_point<chrono::steady_clock> start, end;
    chrono::duration<double, milli> millisecs;

    if (argc != 2 && argc != 4) {
        cerr << "Uso:\n";
        cerr << "./strassen N\n";
        cerr << "./strassen N fileA fileB\n";
        return 1;
    }

    int N = stoi(argv[1]);
    matrix m1, m2;
    if (argc == 2) {
        m1 = create_random_matrix(N);
        m2 = create_random_matrix(N);
    }
    else if (argc == 4) {
        m1 = read_matrix(argv[2], N);
        m2 = read_matrix(argv[3], N);
    }

    int threads = 1;
    cout << "================= MATRIZ 1 ==================" << endl;
    //print_matrix(m1, N);
    cout << "================= MATRIZ 2 ==================" << endl;
    //print_matrix(m2, N);

    // Para saber el tamano de la matriz con potencia de 2
    int closestPowerOf2 = 2;
    if (isPowerOfTwo(N)) {
        closestPowerOf2 = N;
    } else {
        while (closestPowerOf2 < N)
            closestPowerOf2 *= 2;
    }
    matrix m3 = mallocMatrix(closestPowerOf2);
    
    start = std::chrono::steady_clock::now();
        
    // Directivas del preprocesador para dictar los hilos usados
    // tanto serial como paralelamente en base a si se usa OPENMP o no
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        {
            threads = omp_get_num_threads();
            strassen(m1, m2, m3, closestPowerOf2);
        }
    }
    #else
        strassen(m1, m2, m3, closestPowerOf2);
    #endif

    end = std::chrono::steady_clock::now();
    millisecs = end - start;

    cout << "============ MATRIZ 3: RESULTADO ============" << endl;
    //print_matrix(m3, N);

    cout << "Tiempo de duracion: " << millisecs.count() 
         << " milisegundos, con " << threads << " hilos" << endl;
    
    return 0;
}
