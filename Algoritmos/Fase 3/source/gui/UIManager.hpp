#ifndef UI_MANAGER_HPP
#define UI_MANAGER_HPP

#include <raylib.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include "../grafo/Grafo.hpp"
#include "../grafo/Vertice.hpp"
#include "../grafo/Arista.hpp"
#include "../grafo/Ruta.hpp"

/**
 * @class UIManager
 * @brief Gestiona la interfaz gráfica y visualización del mapa y rutas
 */
class UIManager {
public:
    static constexpr int SCREEN_WIDTH = 1000;
    static constexpr int SCREEN_HEIGHT = 700;
    static constexpr int FPS = 60;

    static constexpr Color COLOR_BACKGROUND = {20, 20, 30, 255};
    static constexpr Color COLOR_VERTEX = {100, 200, 255, 255};
    static constexpr Color COLOR_VERTEX_ORIGIN_MIN = {255, 100, 100, 255};  // Rojo claro
    static constexpr Color COLOR_VERTEX_DEST_MIN = {100, 255, 100, 255};    // Verde claro
    static constexpr Color COLOR_VERTEX_ORIGIN_MAX = {200, 0, 0, 255};       // Rojo oscuro
    static constexpr Color COLOR_VERTEX_DEST_MAX = {0, 150, 0, 255};         // Verde oscuro

    static constexpr Color COLOR_EDGE = {150, 150, 150, 100};
    static constexpr Color COLOR_ROUTE_MIN = {60, 60, 255, 255};             // Azul más puro
    static constexpr Color COLOR_ROUTE_MAX = {20, 20, 140, 255};   // Azul oscuro, más marcado
    static constexpr Color COLOR_PERTURB_3_4 = {200, 100, 200, 255};         // Morado
    static constexpr Color COLOR_PERTURB_1_2 = {255, 255, 100, 255};         // Amarillo
    static constexpr Color COLOR_PERTURB_1_4 = {255, 165, 0, 255};           // Naranja
    static constexpr Color COLOR_PERTURB_0 = {100, 200, 255, 255};           // Celeste

    UIManager();
    ~UIManager();

    bool initialize();
    void shutdown();
    bool shouldClose() const;

    void beginFrame();
    void endFrame();


    void drawGraph(const Grafo& grafo, bool colorearPerturbaciones = true);
    void drawVertex(const Vertice& v, Color color = COLOR_VERTEX, float radius = 2.0f);
    void drawEdge(const Vertice& origin, const Vertice& dest, Color color = COLOR_EDGE, float thickness = 1.0f);
    void drawRoute(const Ruta& ruta, const Grafo& grafo, Color color, float thickness);

    /** @brief Dibuja un vértice (por ID) resaltado; no hace nada si no existe. */
    void drawVerticeDestacado(const Grafo& grafo, int idVertice, Color color, float radius = 7.0f);

    /** @brief Leyenda de colores usados en el mapa (requerido por la rúbrica). */
    void drawLegend(float x, float y) const;

    // UI Controls
    void drawTopBar(const std::string& title);
    void drawStats(const std::string& statsText, float x = 10.0f, float y = 50.0f);
    void drawButton(const Rectangle& rect, const std::string& text, Color color);
    bool isButtonClicked(const Rectangle& rect);

    void resetView();
    void setZoomLevel(float zoom);
    float getZoomLevel() const;
    Vector2 getOffset() const;
    void setOffset(Vector2 offset);

    Vector2 worldToScreen(Vector2 worldPos) const;
    Vector2 screenToWorld(Vector2 screenPos) const;

    bool isKeyPressed(int key) const;
    bool isKeyDown(int key) const;
    Vector2 getMousePosition() const;
    float getMouseWheelScroll() const;

    // Actualización de vista según entrada
    void updateView();

private:
    float zoomLevel;
    Vector2 offset;
    Vector2 dragStart;
    bool isDragging;

    // Limites del mapa
    double minLongitude, maxLongitude;
    double minLatitude, maxLatitude;

    void calculateMapBounds(const Grafo& grafo);
    void updateDragging();
    void updateZooming();

    /** @brief Determina el color de una arista según su nivel actual de congestión. */
    Color colorPerturbacion(const Arista& a) const;

    /** @brief Indica si una arista tiene actualmente una perturbación aplicada. */
    bool esPerturbada(const Arista& a) const;
};

#endif 