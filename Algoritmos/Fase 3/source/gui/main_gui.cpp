#include "SimulationManager.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    SimulationManager sim;

    if (argc == 9) {
        std::string archivoVertices = argv[1];
        int numVertices = std::stoi(argv[2]);
        std::string archivoAristas = argv[3];
        int numAristas = std::stoi(argv[4]);
        std::string archivoUsuarios = argv[5];
        int numUsuarios = std::stoi(argv[6]);
        std::string archivoSolicitudes = argv[7];
        int maxSolicitudes = std::stoi(argv[8]);

        sim.loadGraphData(archivoVertices, numVertices, archivoAristas, numAristas, archivoUsuarios, numUsuarios, archivoSolicitudes, maxSolicitudes);
    } else if (argc != 1) {
        std::cerr << "Uso: " << argv[0] << " [<vertices.csv> <numVertices> <edges.csv> <numAristas> " << "<usuarios.csv> <numUsuarios> <solicitudes.csv> <maxSolicitudes>]\n" << "Ejecutando sin argumentos para abrir el menu principal.\n";
    }

    sim.run();
    return 0;
}
