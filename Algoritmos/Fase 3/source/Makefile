.PHONY: all gui run run-gui clean

CC=g++
STD=-std=c++17
WFLAGS=-Wall -Wextra
SFLAGS= # Special flags
APPNAME=main
GUIAPPNAME=main_gui
BUILD=build
ARGS = datasets/vertices_aristas/Gr_vertices.csv 291 datasets/vertices_aristas/Gr_edges.csv 371 datasets/usuarios_solicitudes/Gr_users.csv 10 datasets/usuarios_solicitudes/Gr_requests.csv 57


SRC = main.cpp $(wildcard algoritmos/*.cpp) $(wildcard grafo/*.cpp) $(wildcard lector/*.cpp) $(wildcard usuarios/*.cpp)

GUI_SRC = gui/main_gui.cpp gui/SimulationManager.cpp gui/UIManager.cpp \$(wildcard algoritmos/*.cpp) $(wildcard grafo/*.cpp) $(wildcard lector/*.cpp) $(wildcard usuarios/*.cpp)

GUILIBS=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

all: $(APPNAME)

gui: $(GUIAPPNAME)

$(APPNAME): main.cpp | $(BUILD)
	$(CC) $(STD) $(WFLAGS) $(SFLAGS) -g $(SRC) -o $(APPNAME)

$(GUIAPPNAME): gui/main_gui.cpp gui/SimulationManager.cpp gui/UIManager.cpp | $(BUILD)
	$(CC) $(STD) $(WFLAGS) $(SFLAGS) -g $(GUI_SRC) -o $(GUIAPPNAME) $(GUILIBS)

$(BUILD):
	mkdir -p $@

run:
	./$(APPNAME) $(ARGS)

run-gui:
	./$(GUIAPPNAME)

clean:
	rm -rf $(BUILD) $(APPNAME) $(GUIAPPNAME)
