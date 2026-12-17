P4C    ?= p4c-bm2-ss
PYTHON ?= python3

.PHONY: build run controller test clean

build: build/counters.json

build/counters.json: p4/counters.p4
	mkdir -p build
	$(P4C) --std p4-16 -o build/counters.json p4/counters.p4

# Terminal 1: Mininet y CLI
run: build
	sudo env "PATH=$$PATH" $(PYTHON) topology/network.py

# Terminal 2 (Terminal 1 debe ya estar arriba): Controlador lee cada 5 s
controller:
	$(PYTHON) controller/controller.py

# Prueba de inyección de tráfico -> Compara con los contadores
test: build
	sudo env "PATH=$$PATH" $(PYTHON) tests/run_tests.py

clean:
	sudo mn -c
	sudo rm -rf logs/*
	sudo rm -rf results/*
	rm -rf build/*
