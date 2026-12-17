#ifndef PERTURBACIONES_H
#define PERTURBACIONES_H

#include <vector>
#include <unordered_map>
#include <random>
#include <algorithm>
#include <numeric>
#include <cmath>

#include "../grafo/Grafo.hpp"
#include "../grafo/Arista.hpp"
#include "../usuarios/Usuario.hpp"

inline std::mt19937& rngPerturbaciones() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

/** Niveles de congestión posibles para la perturbación de aristas. */
enum class NivelCongestion {
    LEVE,    // VRT = 3/4 VTT
    MEDIA,   // VRT = 1/2 VTT
    ALTA,    // VRT = 1/4 VTT
    CIERRE   // VRT = 0   VTT
};

/** @brief Selecciona cierta cantidad de índices al azar. */
inline std::vector<size_t> seleccionarIndicesAleatorios(size_t n, double porcentaje) {
    size_t cantidad = static_cast<size_t>(std::round(n * porcentaje));
    std::vector<size_t> indices(n);
    std::iota(indices.begin(), indices.end(), 0);
    std::shuffle(indices.begin(), indices.end(), rngPerturbaciones());
    indices.resize(cantidad);
    return indices;
}

/** @brief Aplica un nivel de congestión concreto a una arista. */
inline void aplicarCongestion(Arista& a, NivelCongestion nivel) {
    double vtt = a.getVelocidadPermitida();
    switch (nivel) {
        case NivelCongestion::LEVE:   
            a.setVelocidadReal(vtt * 3.0 / 4.0); 
            break;
        case NivelCongestion::MEDIA:  
            a.setVelocidadReal(vtt * 1.0 / 2.0); 
            break;
        case NivelCongestion::ALTA:   
            a.setVelocidadReal(vtt * 1.0 / 4.0); 
            break;
        case NivelCongestion::CIERRE: 
            a.setVelocidadReal(0.0);             
            break;
    }
}

/** @brief Restaura la VRT de las aristas del grafo a su valor original. */
inline void restaurarAristas(Grafo& grafo) {
    auto& listaAdy = grafo.getListaAdyacenciaMutable();
    for (auto& vecinos : listaAdy)
        for (auto& arista : vecinos)
            arista.setVelocidadReal(arista.getVelocidadPermitida());
}

/** @brief Selecciona al azar el 10% de las aristas y aplica congestión aleatoria. 
 * Tipos de congestión = leve, media, alta o cierre de vía). */
inline void perturbarAristas(Grafo& grafo, double porcentaje = 0.10) {
    auto& listaAdy = grafo.getListaAdyacenciaMutable();

    std::vector<Arista*> todasAristas;
    for (auto& vecinos : listaAdy)
        for (auto& arista : vecinos)
            todasAristas.push_back(&arista);

    std::vector<size_t> indices = seleccionarIndicesAleatorios(todasAristas.size(), porcentaje);
    std::uniform_int_distribution<int> distNivel(0, 3);

    for (size_t idx : indices) {
        NivelCongestion nivel = static_cast<NivelCongestion>(distNivel(rngPerturbaciones()));
        aplicarCongestion(*todasAristas[idx], nivel);
    }
}

/** @brief Guarda una copia de la prioridad original de cada usuario. */
inline std::unordered_map<int, int> guardarPrioridadesOg(const std::unordered_map<int, Usuario>& usuarios) {
    std::unordered_map<int, int> respaldo;
    respaldo.reserve(usuarios.size());
    for (const auto& par : usuarios)
        respaldo[par.first] = par.second.getNivelPrioridad();
    return respaldo;
}

/** @brief Restaura la prioridad de los usuarios a su valor original. */
inline void restaurarUsuarios(std::unordered_map<int, Usuario>& usuarios, const std::unordered_map<int, int>& prioridadesOriginales) {
    for (auto& par : usuarios) par.second.setNivelPrioridad(prioridadesOriginales.at(par.first));
}

/** @brief Selecciona el 10% de los usuarios al azar y aplica P+1 o P+2 */
inline void perturbarUsuarios(std::unordered_map<int, Usuario>& usuarios, double porcentaje = 0.10) {
    std::vector<int> ids;
    ids.reserve(usuarios.size());
    for (const auto& par : usuarios)
        ids.push_back(par.first);

    std::shuffle(ids.begin(), ids.end(), rngPerturbaciones());
    size_t cantidad = static_cast<size_t>(std::round(ids.size() * porcentaje));
    ids.resize(cantidad);

    std::uniform_int_distribution<int> distDelta(1, 2);

    for (int id : ids) {
        int delta = distDelta(rngPerturbaciones());
        Usuario& u = usuarios.at(id);
        int nuevaPrioridad = (u.getNivelPrioridad() + delta) % 3;
        u.setNivelPrioridad(nuevaPrioridad);
    }
}

#endif
