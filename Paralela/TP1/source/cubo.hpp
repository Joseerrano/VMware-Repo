/* Tarea Programada #2: Programación paralela y concurrente
   -- Simulación 3D de la propagación de calor en un cubo --
   Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967) */

#ifndef CUBO_H
#define CUBO_H

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cstring>

#define NUM_STEPS 1000  // Veces que la simulación sera ejecutada

// Cada 100 iteraciones en la simulación se hace un archivo Paraview
#define SAVE_STATE_EVERY 100
#define NUM_ARCHIVES ((NUM_STEPS / SAVE_STATE_EVERY) + 1)

/** 
  * @brief Creación en memoria de un cubo 3D almacenado en un arreglo.
  * 
  * Por medio de la función malloc() es creado un cubo con tipo de dato double
  * y almacenado en un arreglo (array) lineal. El tamaño de los arreglos es N x N x N.
  * 
  * @param N Tamaño de las dimensiones del cubo.
  * @return array Arreglo que almacena un cubo 3D.
*/
double* malloc_3D_array(int N);

/** 
  * @brief Creación en memoria de una matriz que almacena los estados del cubo.
  * 
  * Por medio de la función malloc() es creada una matriz que almacena arreglos pertenecientes
  * a distintos estados del cubo conforme avanza el programa. El "alto" de la matriz se define
  * en base a cuantos archivos son generados (dado por NUM_ARCHIVES).
  * 
  * @param N Tamaño de las dimensiones del cubo.
  * @return matrix Matriz suficientemente grande para almacenar los estados del cubo.
*/
double** malloc_matrix(int N);

/** 
  * @brief Eliminación de una matriz y liberación de la memoria ocupada por esta.
  *
  * Por medio de la función free(), se comienza a iterar sobre las filas de la matriz para
  * eliminar cada una de estas y borrar el puntero que apuntaba a cada una de las filas.
  * 
  * @param matrix Matriz a borrar.
*/
void free_matrix(double** matrix);

/** 
  * @brief Inicialización de cada coordenada o punto del cubo.
  *
  * Las caras laterales y cara superior son inicializados en 100.0
  * La cara inferior es inicializada en 0.0
  * El resto del cubo (el interior) es inicializado con el valor promedio de las 6 caras externas.
  * 
  * @param cube_array Cubo a inicializar (el cubo está contenido linealmente en un arreglo).
  * @param N Tamaño de las dimensiones del cubo.
*/
void initialize(double* cube_array, int N);

/** 
  * @brief Propagación de calor con el método stencil de 6 vecinos.
  *
  * Inspección de cada uno de los puntos (excluyendo las caras externas) del cubo para aplicar en
  * estos el método stencil, el cual toma en cada punto sus 6 vecinos (arriba, abajo, derecha, 
  * izquierda, frente y atrás) y actualiza el valor del punto conforme al promedio de sus vecinos.
  * 
  * @param array_old Previo estado del cubo a la propagación de calor.
  * @param array_new Nuevo estado del cubo con la propagación de calor aplicada.
  * @param N Tamaño de las dimensiones del cubo.
*/
void stencil_calculation(double* array_old, double* array_new, int N);

/** 
  * @brief Método principal que ejecuta la propagación de calor en el cubo.
  *
  * Método ejecutor de la propagación de calor en el cubo por una determinada 
  * cantidad de veces (dado por NUM_STEPS), junto con el almacenamiento (cada 100 iteraciones 
  * dado por SAVE_STATE_EVERY) del historial del estado del a través del programa.
  * 
  * @param array_old Previo estado del cubo a la propagación de calor.
  * @param array_new Nuevo estado del cubo con la propagación de calor aplicada.
  * @param paraview_data Matriz con distintos estados del cubo a través del programa.
  * @param N Tamaño de las dimensiones del cubo.
*/
void simulation (double* array_old, double* array_new, double** paraview_data, int N);

/** 
  * @brief Escritura de archivos (.vtk) para Paraview sobre los estados del cubo.
  *
  * Escribe archivos (.vtk) que guardan los datos del cubo a través del programa. Estos son 
  * archivos legibles para el software Paraview y asi visualizar el progreso del cubo.
  * 
  * @param paraview_data Previo estado del cubo a la propagacion de calor.
  * @param N Tamaño de las dimensiones del cubo.
*/
void write_data_for_paraview(double** paraview_data, int N);

#endif
