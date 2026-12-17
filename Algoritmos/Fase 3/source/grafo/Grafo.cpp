#include "Grafo.hpp"

Grafo::Grafo() {
    this->reutilizaciones = 0;
}

void Grafo::agregarVertice(const Vertice& vert) {
    index_ID[vert.getId()] = vertices.size();
    vertices.push_back(vert);
    listaAdyacencia.emplace_back();
}

void Grafo::agregarArista(const Arista& ari) {
    size_t origen = index_ID.at(ari.getIdNodoOrigen());
    listaAdyacencia[origen].push_back(ari);

    if (ari.getDireccionVia()) {
        size_t destino = index_ID.at(ari.getIdNodoDestino());
        Arista dobleVia(ari.getIdNodoDestino(), ari.getIdNodoOrigen(),
        ari.getDistMetros(), ari.getVelocidadPermitida(), ari.getVelocidadReal(), ari.getDireccionVia());
        listaAdyacencia[destino].push_back(dobleVia);
    }
}

const Arista& Grafo::getArista(int idNodoOrigen, int idNodoDestino) const{
    size_t index_orig = index_ID.at(idNodoOrigen);    
    for (size_t i = 0; i < listaAdyacencia[index_orig].size(); i++) {
        const Arista& ari = listaAdyacencia[index_orig][i];
        if (ari.getIdNodoDestino() == idNodoDestino) return ari;
    }
    throw std::out_of_range("Arista no encontrada");
}

const Vertice& Grafo::getVertice(int idVertice) const {
    return vertices[index_ID.at(idVertice)];
}

int Grafo::getIndexVert(int idVertice) const {
    return index_ID.at(idVertice);
}

const std::vector<Vertice>& Grafo::getVertices() const {
    return vertices;
}

const std::vector<std::vector<Arista>>& Grafo::getListaAdyacencia() const {
    return listaAdyacencia;
}

std::vector<std::vector<Arista>>& Grafo::getListaAdyacenciaMutable() {
    return listaAdyacencia;
}

std::vector<Arista> Grafo::getAristasDeVertice(int idVertice) const {
    return listaAdyacencia[getIndexVert(idVertice)];
}

size_t Grafo::getReutilizaciones() const {
    return this->reutilizaciones;
}

void Grafo::sumReutilizaciones(size_t reutilizaciones) const {
    this->reutilizaciones += reutilizaciones;
}

void Grafo::resetReutilizaciones() const {
    this->reutilizaciones = 0;
}

double Grafo::velocidadMaximaPermitida()const{
    double maxima = 0.0;
    for (size_t i = 0; i < getVertices().size(); i++) {
        int id = getVertices()[i].getId();
        std::vector<Arista> aristas = getAristasDeVertice(id);
        for (size_t j = 0; j < aristas.size(); j++) {
            double actual = aristas[j].getVelocidadPermitida();
            if(actual > maxima){
                maxima = actual;
            }
        }
    }
    
    return maxima;
}
