#include "Lector.hpp"

/*void lecturaDeArchivos(const std::string archivo_vertices, const int cantidad_vertices, 
const std::string archivo_aristas, const int cantidad_aristas, const std::string archivo_usuarios, 
const int cantidad_usuarios, const std::string archivo_solicitudes, const int maximo_solicitudes) {


}*/

Lector::Lector() : index_nombres_usuarios(0) {}

std::unordered_map<int, std::string> Lector::getNombres_usuarios() const {
    return this->nombres_usuarios;
}

void Lector::add_nombre(int id, std::string nombre) const {
    this->nombres_usuarios[id] = nombre;
}

std::unordered_map<std::string, std::vector<double>> Lector::leerArchivo(const std::string ruta, const std::string tipo) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "ERROR DE LECTURA: Archivo [Ruta = " << ruta << "] no abierto" << std::endl;
    }

    std::unordered_map<std::string, std::vector<double>> datos;
    std::string linea;

    // Lectura de encabezados (strings)
    std::getline(archivo, linea);
    std::stringstream ss(linea);

    std::string encabezado;
    std::vector<std::string> encabezados;

    while (std::getline(ss, encabezado, ',')) {
        limpiar(encabezado);
        encabezados.push_back(encabezado);
        datos[encabezado] = {};
    }

    int id_para_nombre = -1;  // ID del usuario = Índice para el Map nombre_usuarios

    // Lectura del resto del archivo (doubles)
    while (std::getline(archivo, linea)) {
        //std::cout << "LINEA: " << linea << std::endl;

        std::stringstream ss(linea);
        std::string valor;
        int columna = 0;

        while (std::getline(ss, valor, ',')) {
            //std::cout << "ENCABEZADO LEIDO: [" << encabezado << "]\n";
            //std::cout << "columna " << columna << ": [" << valor << "]\n";
            if (columna >= (int)encabezados.size()) {
                std::cerr << "ERROR: demasiadas columnas en archivo " << tipo << "\n";
                break;
            }
            // Col 0 = Guardar el ID del usuario como índice para el Map nombre_usuarios
            if (tipo == "usuarios" && columna == 0)
                id_para_nombre = std::stoi(valor);
            // Col 2 = Nombre del usuario, agregarlo al Map especial nombre_usuarios
            if (tipo == "usuarios" && columna == 2)
                this->add_nombre(id_para_nombre, valor); 
            else
                datos[encabezados[columna]].push_back(std::stod(valor));

            columna++;
        }
    }

    /*std::cout << "RESULTADO FINAL DE " << tipo << "\n";
    for (auto& par : datos)
        std::cout << par.first << " = " << par.second.size() << "\n";*/

    return datos;
}

void Lector::limpiar(std::string& s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' '))
        s.pop_back();

    while (!s.empty() && s.front() == ' ')
        s.erase(s.begin());
}