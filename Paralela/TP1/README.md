# Simulación 3D de la propagación de calor en un cubo

Universidad de Costa Rica  
Semestre I - 2026  
Programación Paralela y Concurrente (CI-0117)  

Tarea Programada Nº 1  
Profesor: Josef Ruzicka González  

***

## Descripción del problema

Implementación y estudio de una solución numérica de la **ecuación del calor 3D en estado estacionario en un dominio cúbico.** El objetivo es simular cómo el calor se difunde dentro de un cubo hasta que alcanza el equilibrio.  

La simulación tiene tanto su implementación secuencial (1 hilo o procesador) como paralela (múltiples hilos o procesadores) utilizando OpenMP en el lenguaje de programación C++.  

Finalmente, los resultados del programa son exportados en archivos .vtk para la **visualización de los estados del cubo a través del programa en el software ParaView.**

![Cubo Estandar](README_assets/CuboEstandar.PNG)

***

## Requisitos

- `g++` con soporte para C++11 (mínimo)
- `make`
- OpenMP (`libomp-dev` en Ubuntu)
- Paraview

Se partirá del supuesto en que la ejecución del programa será realizada en una máquina con el sistema operativo Linux, en específico su variante Ubuntu.

La descarga de Paraview se hace mediante la [página oficial](https://www.paraview.org/download/) o por terminal, en esta se debe seleccionar el sistema operativo (Windows, Linux, macOS) correspondiente a la computadora en donde se ejecutará el programa. Para efectos del ejemplo, se descargará el indicado a Linux.

```bash
sudo apt update
sudo apt install g++ libomp-dev -y
```

***

***NOTA: Para los comandos de limpieza, compilación y ejecución presentados en las siguientes 2 secciones es necesario que el usuario se ubique en la carpeta del proyecto donde sea descargada, ya que en la carpeta general (de donde estás leyendo esto) está el archivo Makefile, el encargado de interpretar los comandos y manipular el código a lo interno.***

***

## Limpieza y Compilación

Para la limpieza y compilación del programa existen múltiples comandos de ejecución definidos en el archivo **Makefile.**

El comando `make clean` **elimina los archivos binarios, ejecutables y archivos de extensión .vtk** generados en ejecuciones o compilaciones pasadas con el propósito de limpiar al programa versiones anteriores y desactualizadas del programa.

```bash
make clean
```

El comando `make serial` ejecuta con **un (1) único hilo o procesador** al programa. Con este se activa la versión serial del programa y **no incluye** a la biblioteca de paralelización **OpenMP en la compilación.**

```bash
make serial
```

El comando `make parallel` ejecuta con **múltiples hilos o procesadores** al programa. Con este se activa la versión paralela del programa y **se incluye** a la biblioteca de paralelización **OpenMP en la compilación** para una correcta paralelización.

```bash
make parallel
```

***

## Ejecución

**Es importante que antes de avanzar a la ejecución, se haya hecho una previa compilación del programa** (excepto en el caso del comando `make local_tests` que ya incluye la compilación del programa en su comando).

El comando `make run` es el ejecutor del programa una vez fue indicado el comando de compilación `make serial` o `make parallel` en base a la versión a ejecutar deseada. Este comando puede ser escrito de tres formas (debe seleccionar alguna de las 3 variaciones para ejecutar el programa):

1. `make run`: Correrá en el respectivo modo (serial o paralelo) previamente indicado, pero con los valores estándar de 1 hilo en el caso serial u 8 hilos en el caso paralelo, además de definir las dimensiones del cubo en 100.
2. `make run N=`: Corre en el modo indicado y permite modificar las dimensiones (N) del cubo.
3. `make run N= THREADS=`: Corre en el modo indicado y permite modificar las dimensiones (N) del cubo y los hilos (THREADS) a implementar en la ejecución. En caso de que previamente haya sido compilado en modo serial, los hilos ingresados no se tomarán en cuenta y volverán a 1.

A continuación, un ejemplo de como se deberían de ver cualquiera de las 3 variaciones del comando de ejecución en terminal:

```bash
make run                  # El programa es ejecutado con dimensiones del cubo e hilos estándar.
make run N=200            # El programa es ejecutado con dimensiones específicas del cubo (N) e hilos estándar.
make run N=200 THREADS=8  # El programa es ejecutado con dimensiones del cubo (N) e hilos (THREADS) específicos.
```

Este programa tiene la característica de poder ser ejecutado en la supercomputadora Kabré, en específico el nodo Kurá (debido al propósito del ejercicio). Para la ejecución del programa debe ser ingresado un valor **[N]** que asigne el número de CPUs a utilizar, pues este valor no fue añadido en el archivo .slurm para que siempre se ajuste a la cantidad de hilos en modo serial o paralelo que se desean y así no acaparar nodos no ocupados.

Hay 2 comandos de ejecución en Kabré para correr el programa:

```bash
sbatch --cpus-per-task=[N] heatcube.slurm  # El programa es ejecutado con dimensiones del cubo e hilos estándar.
sbatch --cpus-per-task=[N] heatcube.slurm [N] [THREADS]  # El programa es ejecutado con dimensiones del cubo (N) e hilos (THREADS) específicos.
```

A modo de ejemplo se presenta el **comando de ejecución** para que el programa proceda con **N = 100** y un número de **hilos = 4 en Kabré** luce así:

```bash
sbatch --cpus-per-task=4 heatcube.slurm 100 4
```

También existen los comandos: `make local_tests`, `make kabre_serial_tests` y `make kabre_parallel_tests` los cuales tienen la tarea de ejecutar múltiples versiones del programa con distintos N e hilos. Las dimensiones del cubo (N) seleccionadas para las pruebas son: 100, 200 y 300; y la cantidad de hilos a implementar son: 1, 2, 4, 8, 16 y 20.

El límite de 20 hilos se da ya que las pruebas cobran mayor válidez al correrlas en el supercomputador Kabré, nodo Kurá; el cual cuenta con 20 núcleos (unidades físicas de procesamiento) entonces el ideal es que se asigne un hilo a cada núcleo, ya que en caso de que un núcleo posea más de 1 hilo esto puede generar problemas de contexto (no todos los hilos permanencen activos ya que los núcleos comienzan a sobrecargarse).

1. `make local_tests`: Corre pruebas tanto seriales como paralelas en la máquina local.
2. `make kabre_serial_tests`: Corre las pruebas seriales (con 1 hilo) en Kabré.
3. `make kabre_parallel_tests`: Corre las pruebas paralelas (con 2, 4, 8, 16 y 20 hilos) en Kabré.

***

## Visualización del cubo en Paraview

Una vez fue descargado el archivo comprimido de Paraview (link en la sección de Requisitos):

1. Se debe de localizar y descomprimir el contenido de esta.
2. Re-ubicarse en la carpeta descomprimida.
3. Ejecutar el bin de Paraview para abrir la interfaz de Paraview.

A continuación un ejemplo del procedimiento tomando en cuenta que el descargable se encuentra en la carpeta local */home/Downloads* y el archivo descargado se llama *ParaView-6.1.0-MPI-Linux-Python3.12-x86_64.tar.gz* (correspondiente a Linux):

```bash
cd /home/Downloads
tar -xvf ParaView-6.1.0-MPI-Linux-Python3.12-x86_64.tar.gz
cd /ParaView-6.1.0-MPI-Linux-Python3.12-x86_64
./bin/paraview
```

![Interfaz De Paraview](README_assets/InterfazDeParaview.PNG)

Una vez la ventana emergente existe, el cargado de archivos .vtk para la visualización del cubo sigue el procedimiento:

1. Ejecutar el programa con los comandos de compilación y ejecución dados en secciones anteriores. Esto es imprescindible ya que Paraview se alimenta de los archivos generados en el programa.

2. Ir a la pestaña superior File, oprimir la opción Open.

3. Esto desplegará otra ventana emergente en donde se debe seleccionar la carpeta de **Paraview_archives** generada por el programa. Es importante mantener la ruta o directorio en donde se ejecutó el programa, ya que Paraview necesita encontrar la dirección exacta en donde está la carpeta **Paraview_archives.**
4. Una vez abierta la carpeta **Paraview_archives** en la ventana emergente, dé doble click para abrir su contenido y seleccione el archivo .vtk que sale (Paraview automáticamente recolecta todos los .vtk generados, no seleccione uno por uno) y oprima el botón **Ok**.
5. Los archivos .vtk ya están dentro de Paraview, ahora oprima el botón de la izquierda **Apply**. Debe de aparecer un cubo únicamente con sus aristas visibles.  
![Cubo Sin Interior](README_assets/CuboSinInterior.PNG)  
6. Para visualizar el cubo correctamente debe de ir a la tercera barra (de arriba a abajo) superior en donde se encuentran 2 menús desplegables con las opciones pre-seleccionadas de `Solid Color` y `Outline`. En estos debe de seleccionar en `Solid Color` la opción de `temperatura` y en `Outline` la opción de `Volume` o `Slice` para la correcta visualización del cubo. Con la opción de `Slice` debe lucir parecido a la siguiente imagen.  
7. Dale al botón de `Play` (El triángulo simple verde orientado a la derecha). **¡Listo!** La animación de la propagación de calor en el cubo debe de estar sucediendo.
![Slice](README_assets/Slice.PNG)

Como recomendación, es mejor visualmente la opción `Slice` ya que esta es una representación 2D de lo que sucede en un plano o capa interior del cubo, pues al ser las fronteras del cubo inmutables, la representación `Volume` no visualiza claramente la propagación de calor ya que las caras externas del cubo obstruyen en ver el interior del cubo.

***

## Estudiantes

**Nombre**: Si Min Liang  
**Carné**: C4G500
**Correo**: [SI.LIANG@ucr.ac.cr](SI.LIANG@ucr.ac.cr)

**Nombre**: José Andrés Serrano Chavarría  
**Carné**: C4J967
**Correo**: [JOSE.SERRANOCHAVARRIA@ucr.ac.cr](JOSE.SERRANOCHAVARRIA@ucr.ac.cr)

***
