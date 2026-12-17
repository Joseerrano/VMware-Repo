#include "Solicitud.hpp"

Solicitud::Solicitud(int id, int idVerticeOrigen, int idVerticeDestino, int nivelPrioridad)
    : id(id), idVerticeOrigen(idVerticeOrigen), idVerticeDestino(idVerticeDestino), nivelPrioridad(nivelPrioridad) {}

Solicitud::Solicitud() : id(0), idVerticeOrigen(0), idVerticeDestino(0), nivelPrioridad(0) {}

int Solicitud::getId() const{
    return id;
}

int Solicitud::getIdVerticeOrigen() const{
    return idVerticeOrigen;
}

int Solicitud::getIdVerticeDestino() const{
    return idVerticeDestino;
}

int Solicitud::getNivelPrioridad() const{
    return nivelPrioridad;
}

void Solicitud::setId(int nuevoId){
    id = nuevoId;
}

void Solicitud::setIdVerticeOrigen(int nuevoIdOrigen){
    idVerticeOrigen = nuevoIdOrigen;
}

void Solicitud::setIdVerticeDestino(int nuevoIdDestino){
    idVerticeDestino = nuevoIdDestino;
}

void Solicitud::setNivelPrioridad(int nuevoNivel){
    nivelPrioridad = nuevoNivel;
}