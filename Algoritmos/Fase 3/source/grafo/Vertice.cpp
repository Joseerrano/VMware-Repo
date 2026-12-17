#include "Vertice.hpp"

//Constructor con parámetros
Vertice::Vertice(int id, double X_longitud, double Y_latitud)
: id(id), X_longitud(X_longitud), Y_latitud(Y_latitud) {}

//Constructor por defecto
Vertice::Vertice() : id(0), X_longitud(0.0), Y_latitud(0.0) {}

//Implementación de Getters
int Vertice::getId() const{
    return id;
}

double Vertice::getX_longitud() const{
    return X_longitud;
}

double Vertice::getY_latitud() const{
    return Y_latitud;
}

//Setters
void Vertice::setId(int nuevoId){
    id = nuevoId;
}

void Vertice::setX_longitud(double nuevaX_longitud){
    X_longitud = nuevaX_longitud;
}

void Vertice::setY_latitud(double nuevaY_latitud){
    Y_latitud = nuevaY_latitud;
}