# Tarea Programada N° 3: Simulación Experimental para el uso de Estructuras de Datos Eficientes utilizables en Sistemas de Asignación de Rutas

Universidad de Costa Rica  
Curso: Análisis de Algoritmos y Estructuras de Datos (CI-0116)  
Profesor: Dr. Allan Berrocal Rojas  
Ciclo lectivo: Semestre I - 2026  

## Descripción del problema

Implementación de un sistema de asignación de rutas que modela algunos sectores viales costarricenses mediante un grafo dirigido (Vértices, Aristas) sobre el cual se calculan caminos óptimos mediante tres algoritmos de búsqueda de caminos mínimos: Dijkstra, A* (Asterisco) y Floyd-Warshall.

![Screenshot Interfaz](doc/README_assets/ss_gui.PNG)

Los resultados de este proyecto satisfacen el objetivo de comparar el comportamiento de las tres estrategias de búsqueda de caminos bajo condiciones de tráfico dinámicas y no ideales (en cada ciclo de simulación son perturbados el 10% de las rutas y el 10% de usuarios para alterar su velocidad real de ruta y nivel de prioridad respectivamente), por medio de diferencias en tiempo de cómputo, calidad de las rutas (TEV/TTV) y capacidad de reutilización de información ya calculada; se logró identificar la superioridad del algoritmo A* ante este problema, siguiendole el algoritmo de Dijkstra y finalmente el algoritmo Floyd-Warshall, siendo este el más retardado en tiempo en su ejecución.

## Ejecución del programa

1. Descargar el contenido del repositorio y tener el compilador de C++ (como mínimo la versión **g++ 13.3.0**), además de también contar con la biblioteca gráfica **Raylib** para la interfaz del mapa (si no sabes como descargarla, puedes visitir este [link](https://www.raylib.com/) para encontrar información, código fuente y guía de instalación).
2. Ubicarse en la terminal o línea de comandos en la carpeta llamada *source*.
3. Escribir y ejecutar: `make clean; make`
4. Ejecutar el programa indicando los archivos y cantidades de vértices, aristas, usuarios y solicitudes del mapa a simular, por ejemplo:

    ```
    ./run datasets/vertices_aristas/He_vertices.csv 6086 \
            datasets/vertices_aristas/He_edges.csv 7425 \
            datasets/usuarios_solicitudes/He_users.csv 300 \
            datasets/usuarios_solicitudes/He_requests.csv 250
    ```

5. Responder `Y` cuando el programa pregunte si desea realizar una simulación, e indicar la cantidad de ciclos de simulación a ejecutar.
6. También puedes ejecutar una **interfaz gráfica** por medio de los comandos `make clean; make gui; make run-gui` y esta desplegará un menú de opciones sobre cuál ciudad quieres visualizar y con que algoritmo (además de las estadísticas de este).
7. ¡Listo! Ya deben de estar ejecutándose los algoritmos de Asterisco, Dijkstra y Floyd-Warshall sobre las solicitudes de los usuarios, reportando en pantalla las estadísticas de cada ciclo de simulación.

## Estudiantes

**Nombre**: José Andrés Serrano Chavarría  
**Carnet**: C4J967  
**Correo**: [JOSE.SERRANOCHAVARRIA@ucr.ac.cr](JOSE.SERRANOCHAVARRIA@ucr.ac.cr)

**Nombre**: Daniel Rodríguez Ruiz  
**Carnet**: C4J199  
**Correo**: [DANIEL.RODRIGUEZRUIZ@ucr.ac.cr](DANIEL.RODRIGUEZRUIZ@ucr.ac.cr)
***