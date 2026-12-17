.PHONY: all bin build run clean

CC = g++
STD = -std=c++11
WFLAGS = -Wall -Wextra -O2
SFLAGS = # Special flags
REMOVE_PARALLEL_FLAGS = -Wno-unknown-pragmas
OMPFLAGS = -fopenmp
APPNAME=shear


# Directorios
BIN=bin
BUILD=build
SRC=.
INC=.

DIRS = $(shell find -L $(SRC) -type d)
FSOURCE = $(wildcard *.cpp)
FSOURCE_NO_MAIN = $(filter-out $(SRC)/main.cpp, $(FSOURCE))
FHEADER = $(wildcard $(INC)/*.hpp)
FOBJECT = $(FSOURCE:$(SRC)/%.cpp=$(BUILD)/%.o)

all: $(APPNAME)

$(APPNAME): $(FOBJECT)
	$(CC) $(FOBJECT) -o $@ $(STD) $(SFLAGS) -g

$(BUILD)/%.o: $(SRC)/%.cpp $(FHEADER) | $(BUILD)
	$(CC) $(STD) $(WFLAGS) $(SFLAGS) -g -I$(INC) -c $< -o $@

$(BIN):
	mkdir -p $@

$(BUILD):
	mkdir -p $@

# make serial -> No agrega el flag -fopenmp al compilar
serial: SFLAGS=$(REMOVE_PARALLEL_FLAGS)
serial: clean all
# make parallel -> Agrega el flag -fopenmp al compilar
parallel: SFLAGS=$(OMPFLAGS)
parallel: clean all

run:
	./$(APPNAME)

clean:
	rm -rf $(BUILD) $(APPNAME)
