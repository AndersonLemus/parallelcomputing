#include <iostream>
#include <vector>
#include <cstdlib> //Para rand() y srand()
#include <ctime>
#include <chrono>


//Algoritmo de multiplicación de matrices.
// Recordar: c[i][j] = sumatoria(A)
void multiplicarMatriz(double* A, double* B, double* C, int N){
    for(int i = 0; i < N; ++i)
    {
        for(int j = 0; j < N; ++j)
        {
            for(int k = 0; k < N; ++k)
            {
                C[i * N + j] += A[i * N + k] * B[k * N + j];
            }
        }
    } 
}

//función para llenar matrices (Reutilizable).
void llenarMatriz(double* m, int total) {
    for (int i = 0; i < total; ++i)
    {
        m[i] = std::rand() % 10;
    } 
}

int main(int argc, char* argv[]) {

    //Validar que el usuario escribio correctamente el tamaño de la matriz
    if(argc < 2){
        std::cout << "Error, faltan datos. Uso: ./matriz <N>" << std::endl;
        return 1;
    }

    //Se convierte el argumento a un número entero.
    int N = std::atoi(argv[1]); // se parte de la idea de que el char que se pasa es un número.
    int totalElements= N * N;
    std::srand(std::time(0)); //time<(0) calcula el numero de segundos desde 1970 y srand calcula el //srand stands for set random seed
  

    /////                                    //////
    ///// ---------     malloc()   --------- //////
    /////                                    //////
    auto start1 = std::chrono::high_resolution_clock::now();
    double* mA = (double*)std::malloc(totalElements * sizeof(double));
    double* mB = (double*)std::malloc(totalElements * sizeof(double));
    double* mC = (double*)std::calloc(totalElements, sizeof(double)); //calloc inicializa en 0.

    llenarMatriz(mA, totalElements);
    llenarMatriz(mB, totalElements);
    multiplicarMatriz(mA,mB,mC, N);
    
    std::free(mA); 
    std::free(mB);
    std::free(mC);

    auto end1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t1 = end1 - start1;
    /////                                 //////
    ///// ---------    new()   ---------- //////
    /////                                 //////
    std::srand(std::time(0));
    auto start2 = std::chrono::high_resolution_clock::now();
    double* nA = new double[totalElements];
    double* nB = new double[totalElements];
    double* nC = new double[totalElements](); // () ayuda a inicializar el vector en cero.
    
    llenarMatriz(nA, totalElements);
    llenarMatriz(nB, totalElements);
    multiplicarMatriz(nA, nB, nC, N);
    
    delete[] nA; 
    delete[] nB;
    delete[] nC;

    auto end2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t2 = end2 - start2;
    /////                                      //////
    ///// ---------     vector<>    ---------- //////
    /////                                      //////
    std::srand(std::time(0));
    auto start3 = std::chrono::high_resolution_clock::now();
    //Creación de los vectores usando vectores de una dimension (row major) usando std::vector para que se destruyan y no ocupen memoria.
    std::vector<double> A(totalElements);
    std::vector<double> B(totalElements);
    std::vector<double> C(totalElements, 0.0); //Matriz de resultado inicializada en cero.

    // 4. valores aleatorios  entonces std::rand() usa la semilla generada en el momento de ejecucion.
    llenarMatriz(A.data(), totalElements);
    llenarMatriz(B.data(), totalElements);


    for(int i = 0; i < N; ++i)
    {
        for(int j = 0; j < N; ++j)
        {
            for(int k = 0; k < N; ++k)
            {
                C[i * N + j] += A[i * N + k] * B[k * N + j];
            }
        }
    }
    auto end3 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t3 = end3 - start3;
    /////                                            //////
    ///// ---------     vector<vector>    ---------- //////
    /////                                            //////
    std::srand(std::time(0));
    auto start4 = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<double>> vvA(N, std::vector<double>(N)); 
    std::vector<std::vector<double>> vvB(N, std::vector<double>(N)); 
    std::vector<std::vector<double>> vvC(N, std::vector<double>(N, 0.0)); 

   for(int i = 0; i < N; ++i) 
   {
    for(int j = 0; j < N; ++j) {
        vvA[i][j] = std::rand() % 10;
    }
}

    for(int i = 0; i < N; ++i) 
    {
        for(int j = 0; j < N; ++j) 
        {
            vvB[i][j] = std::rand() % 10;
        }
    }


    for(int i = 0; i < N; ++i)
    {
        for(int j = 0; j < N; ++j)
        {
            for(int k = 0; k < N; ++k)
            {
                vvC[i][j] += vvA[i][k] * vvB[k][j];
            }
        }
    }

    auto end4 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t4 = end4 - start4;

    // --- RESULTADOS FINALES ---
    std::cout << "N = " << N << std::endl;
    std::cout << "Tiempo Malloc: " << t1.count() << "s" << std::endl;
    std::cout << "Tiempo New:    " << t2.count() << "s" << std::endl;
    std::cout << "Tiempo Vector: " << t3.count() << "s" << std::endl;
    std::cout << "Tiempo Vector de vectores: " << t4.count() << "s" << std::endl;

    
   return 0; 
}