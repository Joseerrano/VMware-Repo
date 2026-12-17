#  Tarea Programada #2: Programación paralela y concurrente
#  ======= N-Body Problem - Interacción de Partículas =======
#  Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967)

.PHONY: all bin build run clean

CC=mpicxx
STD=-std=c++11
WFLAGS=-Wall -Wextra
SFLAGS= # Special flags
ASAN=-fsanitize=address

# Flags especiales que le ordena al compilador poner como prioridad el optimizar
OPTFLAGS=-O3 -march=native

REMOVE_PARALLEL_FLAGS = -Wno-unknown-pragmas
OMPFLAGS=-fopenmp
APPNAME=cenatMD

# Directorios
BIN=bin
BUILD=build
SRC=source
INC=source

DIRS = $(shell find -L $(SRC) -type d)
FSOURCE = $(wildcard $(DIRS:%=%/*.cpp))
FHEADER = $(wildcard $(INC)/*.hpp)
FOBJECT = $(FSOURCE:$(SRC)/%.cpp=$(BUILD)/%.o)

all: $(APPNAME)

$(APPNAME): $(FOBJECT)
	$(CC) $(FOBJECT) -o $@ $(SFLAGS) -g -lm

$(BUILD)/%.o: $(SRC)/%.cpp $(FHEADER) | $(BUILD)
	$(CC) $(STD) $(WFLAGS) $(SFLAGS) $(OPTFLAGS) -g -I$(INC) -c $< -o $@

$(BIN):
	mkdir -p $@

$(BUILD):
	mkdir -p $@

# make serial -> No agrega el flag -fopenmp al compilar
serial: SFLAGS=$(REMOVE_PARALLEL_FLAGS)
serial: clean $(APPNAME)
# make parallel -> Agrega el flag -fopenmp al compilar
parallel: SFLAGS=$(OMPFLAGS) -Wno-cast-function-type
parallel: clean $(APPNAME)
# make asan -> Sanitizer asan (para el buen uso de la memoria) incluido en la compilación
asan: SFLAGS=$(ASAN) OPTFLAGS=-O0
asan: clean $(APPNAME)

# El programa corre con parámetros estándar
run:
	mpiexec -np 5 ./cenatMD 100 100 1 1

clean:
	rm -rf $(BUILD) $(APPNAME)
	rm -rf paraview_archives/*

# Automatización de pruebas localmente
local_tests:
	@for N in 100 200 300; do \
		for T in 1 2 4 8 16 20; do \
			printf "\n=================================================\n"; \
			printf "\nPrueba local con -> N=%s Hilos=%s\n\n" $$N $$T; \
			if [ $$T -eq 1 ]; then \
				make serial; \
				./main $$N $$T; \
			else \
				make parallel; \
				OMP_NUM_THREADS=$$T ./main $$N $$T; \
			fi; \
		done; \
	done; \
	printf "=======================================================";

# Pruebas seriales en Kabré
# Los while son necesarios para que se ejecute un job a la vez, si no,
# son mandados todos a la vez y se saturan los nodos de Kabré
kabre_serial_tests:
	@printf "\n============= Pruebas seriales en Kabré: Nodo Kurá ===================\n"; \
	for N in 100 200 300; do \
		printf "   Prueba con N = %s en ejecución ===================\n" $$N; \
		JOBID=$$(sbatch --parsable --cpus-per-task=1 heatcube.slurm 1 $$N); \
		while squeue -j $$JOBID | grep -q $$JOBID; do \
			sleep 1; \
		done; \
		printf "   Prueba con N = %s finalizada ===================\n" $$N; \
	done
	printf "\n============= Pruebas seriales en Kabré terminadas c: ================\n"; \

# Automatización de pruebas paralelas en Kabré
kabre_parallel_tests:
	@printf "\n============= Pruebas paralelas en Kabré: Nodo Kurá ===================\n"; \
	for N in 100 200 300; do \
		printf "   Prueba con N = %s en ejecución ===================\n" $$N; \
		for T in 2 4 8 16 20; do \
			JOBID=$$(sbatch --parsable --cpus-per-task=$$T heatcube.slurm $$T $$N); \
			while squeue -j $$JOBID | grep -q $$JOBID; do \
				sleep 1; \
			done; \
		done; \
		printf "   Prueba con N = %s finalizada ===================\n" $$N; \
	done; \
	printf "\n============= Pruebas paralelas en Kabré terminadas c: ================\n"; \
