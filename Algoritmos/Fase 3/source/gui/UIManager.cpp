#include "UIManager.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <stdexcept>

UIManager::UIManager()
    : zoomLevel(1.0f), offset({0, 0}), dragStart({0, 0}), isDragging(false),
      minLongitude(0), maxLongitude(1), minLatitude(0), maxLatitude(1) {
}

UIManager::~UIManager() {
    if (IsWindowReady()) {
        shutdown();
    }
}

bool UIManager::initialize() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "SEpuEDEuSAR - Route Navigation Simulator");
    SetTargetFPS(FPS);
    if (!IsWindowReady()) {
        std::cerr << "Error: No se pudo inicializar la ventana de Raylib" << std::endl;
        return false;
    }
    return true;
}

void UIManager::shutdown() {
    if (IsWindowReady()) {
        CloseWindow();
    }
}

bool UIManager::shouldClose() const {
    return WindowShouldClose();
}

void UIManager::beginFrame() {
    BeginDrawing();
    ClearBackground(COLOR_BACKGROUND);
    updateView();
}

void UIManager::endFrame() {
    EndDrawing();
}

void UIManager::updateView() {
    updateDragging();
    updateZooming();
}

void UIManager::updateDragging() {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isDragging = true;
        dragStart = GetMousePosition();
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        isDragging = false;
    }
    if (isDragging && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 currentMouse = GetMousePosition();
        offset.x += currentMouse.x - dragStart.x;
        offset.y += currentMouse.y - dragStart.y;
        dragStart = currentMouse;
    }
}

void UIManager::updateZooming() {
    float wheelScroll = GetMouseWheelMove();
    if (wheelScroll != 0) {
        float zoomFactor = 1.1f;
        float newZoom = zoomLevel * std::pow(zoomFactor, wheelScroll);
        newZoom = std::max(0.1f, std::min(5.0f, newZoom));
        Vector2 mousePos = GetMousePosition();
        offset.x = mousePos.x - (mousePos.x - offset.x) * (newZoom / zoomLevel);
        offset.y = mousePos.y - (mousePos.y - offset.y) * (newZoom / zoomLevel);
        zoomLevel = newZoom;
    }
}


bool UIManager::esPerturbada(const Arista& a) const {
    double vp = a.getVelocidadPermitida();
    if (vp <= 0.0) return false;
    return (a.getVelocidadReal() / vp) < 0.999;
}

Color UIManager::colorPerturbacion(const Arista& a) const {
    double vp = a.getVelocidadPermitida();
    if (vp <= 0.0) return COLOR_EDGE;

    double ratio = a.getVelocidadReal() / vp;

    if (ratio >= 0.999) return COLOR_EDGE;         // Sin perturbación
    if (ratio <= 0.001) return COLOR_PERTURB_0;     // VRT0   -> Celeste (vía cerrada)
    if (ratio <= 0.375) return COLOR_PERTURB_1_4;   // VRT1/4 -> Naranja
    if (ratio <= 0.625) return COLOR_PERTURB_1_2;   // VRT1/2 -> Amarillo
    return COLOR_PERTURB_3_4;                       // VRT3/4 -> Morado
}


void UIManager::drawGraph(const Grafo& grafo, bool colorearPerturbaciones) {
    calculateMapBounds(grafo);

    // Dibujar aristas usando la lista de adyacencia
    const auto& listaAdyacencia = grafo.getListaAdyacencia();
    for (size_t i = 0; i < listaAdyacencia.size(); ++i) {
        for (const auto& arista : listaAdyacencia[i]) {
            int idOrigen = arista.getIdNodoOrigen();
            int idDestino = arista.getIdNodoDestino();

            int indexOrigen = grafo.getIndexVert(idOrigen);
            int indexDestino = grafo.getIndexVert(idDestino);

            if (indexOrigen >= 0 && indexDestino >= 0) {
                const Vertice& vertOrigen = grafo.getVertices()[indexOrigen];
                const Vertice& vertDestino = grafo.getVertices()[indexDestino];

                if (colorearPerturbaciones && esPerturbada(arista)) {
                    drawEdge(vertOrigen, vertDestino, colorPerturbacion(arista), 1.2f);
                } else {
                    drawEdge(vertOrigen, vertDestino, COLOR_EDGE, 1.0f);
                }
            }
        }
    }

    //Dibujar vértices
    const auto& vertices = grafo.getVertices();
    for (const auto& vertice : vertices) {
        drawVertex(vertice, COLOR_VERTEX, 0.8f);
    }
}

void UIManager::drawVertex(const Vertice& v, Color color, float radius) {
    Vector2 screenPos = worldToScreen({(float)v.getX_longitud(), (float)v.getY_latitud()});
    if (screenPos.x >= -10 && screenPos.x <= SCREEN_WIDTH + 10 &&
        screenPos.y >= -10 && screenPos.y <= SCREEN_HEIGHT + 10) {
        DrawCircle((int)screenPos.x, (int)screenPos.y, radius * zoomLevel, color);
    }
}

void UIManager::drawEdge(const Vertice& origin, const Vertice& dest, Color color, float thickness) {
    Vector2 screenOrigin = worldToScreen({(float)origin.getX_longitud(), (float)origin.getY_latitud()});
    Vector2 screenDest = worldToScreen({(float)dest.getX_longitud(), (float)dest.getY_latitud()});
    DrawLineEx(screenOrigin, screenDest, thickness * zoomLevel, color);
}

void UIManager::drawRoute(const Ruta& ruta, const Grafo& grafo, Color color, float thickness) {
    const auto& aristas = ruta.getRutaSeguida();

    for (const auto& arista : aristas) {
        int idOrigen = arista.getIdNodoOrigen();
        int idDestino = arista.getIdNodoDestino();

        int indexOrigen = grafo.getIndexVert(idOrigen);
        int indexDestino = grafo.getIndexVert(idDestino);

        if (indexOrigen >= 0 && indexDestino >= 0) {
            const Vertice& vertOrigen = grafo.getVertices()[indexOrigen];
            const Vertice& vertDestino = grafo.getVertices()[indexDestino];
            drawEdge(vertOrigen, vertDestino, color, thickness);
        }
    }
}

void UIManager::drawVerticeDestacado(const Grafo& grafo, int idVertice, Color color, float radius) {
    if (idVertice < 0) return;
    try {
        int index = grafo.getIndexVert(idVertice);
        if (index >= 0) drawVertex(grafo.getVertices()[index], color, radius);
    } catch (const std::exception&) {
        //si el ID no fue en el grafo actual se ignora 
    }
}

void UIManager::drawLegend(float x, float y) const {
    struct Item { Color color; const char* label; };
    const Item items[] = {
        { COLOR_VERTEX_ORIGIN_MIN, "Origen u_min (TEV menor)"  },
        { COLOR_VERTEX_DEST_MIN,   "Destino v_min (TEV menor)" },
        { COLOR_VERTEX_ORIGIN_MAX, "Origen u_max (TEV mayor)"  },
        { COLOR_VERTEX_DEST_MAX,   "Destino v_max (TEV mayor)" },
        { COLOR_ROUTE_MIN,   "Ruta de menor TEV"    },
        { COLOR_ROUTE_MAX,   "Ruta de mayor TEV"    },
        { COLOR_PERTURB_3_4, "Perturbacion VRT 3/4" },
        { COLOR_PERTURB_1_2, "Perturbacion VRT 1/2" },
        { COLOR_PERTURB_1_4, "Perturbacion VRT 1/4" },
        { COLOR_PERTURB_0,   "Via cerrada (VRT 0)"  },
    };
    const int n = (int)(sizeof(items) / sizeof(items[0]));
    const float rowH = 18.0f;

    DrawRectangle((int)x - 8, (int)y - 8, 235, (int)(n * rowH) + 16, {0, 0, 0, 190});
    DrawText("LEYENDA", (int)x, (int)y - 4, 14, WHITE);
    for (int i = 0; i < n; i++) {
        float yy = y + 18.0f + i * rowH;
        DrawRectangle((int)x, (int)(yy + 2), 12, 12, items[i].color);
        DrawText(items[i].label, (int)x + 18, (int)yy, 11, WHITE);
    }
}

void UIManager::drawTopBar(const std::string& title) {
    DrawRectangle(0, 0, SCREEN_WIDTH, 40, {0, 0, 0, 200});
    DrawText(title.c_str(), 10, 10, 20, WHITE);
}

void UIManager::drawStats(const std::string& statsText, float x, float y) {
    DrawText(statsText.c_str(), (int)x, (int)y, 12, WHITE);
}

void UIManager::drawButton(const Rectangle& rect, const std::string& text, Color color) {
    DrawRectangleRec(rect, color);
    DrawRectangleLines((int)rect.x, (int)rect.y, (int)rect.width, (int)rect.height, WHITE);
    int textWidth = MeasureText(text.c_str(), 16);
    DrawText(text.c_str(), (int)(rect.x + (rect.width - textWidth) / 2), (int)(rect.y + (rect.height - 16) / 2), 16, WHITE);
}

bool UIManager::isButtonClicked(const Rectangle& rect) {
    Vector2 mousePos = GetMousePosition();
    return CheckCollisionPointRec(mousePos, rect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void UIManager::resetView() {
    zoomLevel = 1.0f;
    offset = {0, 0};
}

void UIManager::setZoomLevel(float zoom) {
    zoomLevel = std::max(0.1f, std::min(5.0f, zoom));
}

float UIManager::getZoomLevel() const {
    return zoomLevel;
}

Vector2 UIManager::getOffset() const {
    return offset;
}

void UIManager::setOffset(Vector2 newOffset) {
    offset = newOffset;
}

Vector2 UIManager::worldToScreen(Vector2 worldPos) const {
    if (maxLongitude == minLongitude || maxLatitude == minLatitude) {
        return {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
    }

    float normalizedX = (worldPos.x - (float)minLongitude) / ((float)(maxLongitude - minLongitude));
    float normalizedY = (worldPos.y - (float)minLatitude) / ((float)(maxLatitude - minLatitude));

    normalizedY = 1.0f - normalizedY;

    float screenX = normalizedX * SCREEN_WIDTH * zoomLevel + offset.x;
    float screenY = normalizedY * SCREEN_HEIGHT * zoomLevel + offset.y;

    return {screenX, screenY};
}

Vector2 UIManager::screenToWorld(Vector2 screenPos) const {
    float normalizedX = (screenPos.x - offset.x) / (SCREEN_WIDTH * zoomLevel);
    float normalizedY = (screenPos.y - offset.y) / (SCREEN_HEIGHT * zoomLevel);
    normalizedY = 1.0f - normalizedY;
    float worldX = normalizedX * ((float)maxLongitude - (float)minLongitude) + (float)minLongitude;
    float worldY = normalizedY * ((float)maxLatitude - (float)minLatitude) + (float)minLatitude;
    return {worldX, worldY};
}

bool UIManager::isKeyPressed(int key) const {
    return IsKeyPressed(key);
}

bool UIManager::isKeyDown(int key) const {
    return IsKeyDown(key);
}

Vector2 UIManager::getMousePosition() const {
    return GetMousePosition();
}

float UIManager::getMouseWheelScroll() const {
    return GetMouseWheelMove();
}

void UIManager::calculateMapBounds(const Grafo& grafo) {
    const auto& vertices = grafo.getVertices();
    if (vertices.empty()) return;

    size_t n = vertices.size();

    if (n < 50) {
        // Pocos vértices: usar el mínimo/máximo exacto.
        minLongitude = maxLongitude = vertices[0].getX_longitud();
        minLatitude  = maxLatitude  = vertices[0].getY_latitud();
        for (const auto& v : vertices) {
            minLongitude = std::min(minLongitude, v.getX_longitud());
            maxLongitude = std::max(maxLongitude, v.getX_longitud());
            minLatitude  = std::min(minLatitude, v.getY_latitud());
            maxLatitude  = std::max(maxLatitude, v.getY_latitud());
        }
    } else {

        std::vector<double> lons(n), lats(n);
        for (size_t i = 0; i < n; i++) {
            lons[i] = vertices[i].getX_longitud();
            lats[i] = vertices[i].getY_latitud();
        }
        auto percentil = [](std::vector<double> datos, double p) -> double {
            size_t idx = std::min(datos.size() - 1, (size_t)(datos.size() * p));
            std::nth_element(datos.begin(), datos.begin() + idx, datos.end());
            return datos[idx];
        };
        minLongitude = percentil(lons, 0.01);
        maxLongitude = percentil(lons, 0.99);
        minLatitude  = percentil(lats, 0.01);
        maxLatitude  = percentil(lats, 0.99);
    }

    // Asegurar que no sea cero
    if (minLongitude == maxLongitude) maxLongitude = minLongitude + 1;
    if (minLatitude == maxLatitude) maxLatitude = minLatitude + 1;

    double marginX = (maxLongitude - minLongitude) * 0.1;
    double marginY = (maxLatitude - minLatitude) * 0.1;
    minLongitude -= marginX;
    maxLongitude += marginX;
    minLatitude -= marginY;
    maxLatitude += marginY;
}
