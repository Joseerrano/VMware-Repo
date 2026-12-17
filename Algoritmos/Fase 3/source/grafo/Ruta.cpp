#include "Ruta.hpp"

Ruta::Ruta() : tiempoEstimadoViaje(0.0), tiempoTeoricoViaje(0.0) {}

double Ruta::getTiempoEstimadoViaje() const{
    return tiempoEstimadoViaje;
}

double Ruta::getTiempoTeoricoViaje() const{
    return tiempoTeoricoViaje;
}

const std::vector<Arista>& Ruta::getRutaSeguida() const{
    return rutaSeguida;
}

void Ruta::setTiempoEstimadoViaje(double nuevoTiempo){
    tiempoEstimadoViaje = nuevoTiempo;
}

void Ruta::setTiempoTeoricoViaje(double nuevoTiempo){
    tiempoTeoricoViaje = nuevoTiempo;
}

void Ruta::agregarArista(const Arista& arista){
    rutaSeguida.push_back(arista);
}

double Ruta::calcularTiempoTeorico(const std::vector<Arista>& rutaSeguida) const {
    double tiempoTeoricoDeViaje = 0.0;
    for (size_t i = 0; i < rutaSeguida.size(); i++) {
        tiempoTeoricoDeViaje += rutaSeguida[i].getDistMetros() / rutaSeguida[i].getVelocidadPermitida();
    }
    return tiempoTeoricoDeViaje;
}
