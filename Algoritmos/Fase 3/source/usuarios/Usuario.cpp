#include "Usuario.hpp"

Usuario::Usuario(int id, const std::string& nombre, int nivelPrioridad) : id(id), nombre(nombre), nivelPrioridad(nivelPrioridad){}

Usuario::Usuario() : id(0), nombre(""), nivelPrioridad(0){}

int Usuario::getId() const{ 
    return id; 
}

const std::string& Usuario::getNombre() const{ 
    return nombre; 
}

int Usuario::getNivelPrioridad() const{ 
    return nivelPrioridad; 
}

void Usuario::setId(int nuevoId) { 
    id = nuevoId; 
}
void Usuario::setNombre(const std::string& nuevoNombre) { 
    nombre = nuevoNombre; 
}

void Usuario::setNivelPrioridad(int nuevoNivel) { 
    nivelPrioridad = nuevoNivel; 
}