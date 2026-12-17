#include "Arista.hpp"

Arista::Arista(int idNodoOrigen, int idNodoDestino, double distMetros, double velocidadPermitida, double velocidadReal, bool direccionVia)
    : idNodoOrigen(idNodoOrigen), idNodoDestino(idNodoDestino), distMetros(distMetros), velocidadReal(velocidadReal), velocidadPermitida(velocidadPermitida), direccionVia(direccionVia){}

Arista::Arista()
    : idNodoOrigen(0), idNodoDestino(0), distMetros(0.0), velocidadPermitida(0.0), velocidadReal(0.0), direccionVia(true){}

//Getters 
int Arista::getIdNodoOrigen() const{
    return idNodoOrigen;
}

int Arista::getIdNodoDestino() const{
    return idNodoDestino;
}

double Arista::getDistMetros() const{
    return distMetros;
}

double Arista::getVelocidadPermitida() const{
    return velocidadPermitida;
}

bool Arista::getDireccionVia() const{
    return direccionVia;
}

double Arista::getVelocidadReal() const{
    return velocidadReal;
}

//Setters 
void Arista::setIdNodoOrigen(int nuevoIdOrigen){
    idNodoOrigen = nuevoIdOrigen;
}

void Arista::setIdNodoDestino(int nuevoIdDestino){
    idNodoDestino = nuevoIdDestino;
}

void Arista::setDistMetros(double nuevaDist){
    distMetros = nuevaDist;
}

void Arista::setVelocidadPermitida(double nuevaVelocidad){
    velocidadPermitida = nuevaVelocidad;
}

void Arista::setDireccionVia(bool esDobleSentido){
    direccionVia = esDobleSentido;
}

void Arista::setVelocidadReal(double nuevaVelocidadReal){
    velocidadReal = nuevaVelocidadReal;
}
