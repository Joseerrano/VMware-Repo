# ShearSort — CI-0117 Programación Paralela y Concurrente

Implementación del algoritmo **Shear Sort** en C++ (version secuencial y paralela usando OpenMP).

---

## Requisitos

- `g++` con soporte para C++17
- `make`
- OpenMP (`libomp-dev` en Ubuntu)

```bash
sudo apt update
sudo apt install g++ libomp-dev -y
```

---

## Compilación

### Versión secuencial
```bash
make serial
```

### Versión paralela (con OpenMP)
```bash
make parallel
```

### Limpiar binarios
```bash
make clean
```

---

## Ejecución

### Opción 1 — Matriz aleatoria de N×N
```bash
./shear N
```

Ejemplo:
```bash
./shear 1000
```

### Opción 2 — Leer matriz desde archivo
```bash
./shear N archivo.txt
```

Ejemplo:
```bash
./shear 5 archivo.txt
```

El archivo debe contener N×N enteros separados por espacios o saltos de línea.

---

## Controlar número de hilos (versión paralela)

```bash
OMP_NUM_THREADS=4  ./shear 1000
OMP_NUM_THREADS=8  ./shear 1000
OMP_NUM_THREADS=16 ./shear 1000
```


## Formato de salida

```
Matriz aleatoria generada: 1000x1000
Modo: paralelo  |  Hilos: 16

Matriz original:
  ...

Matriz ordenada:
  ...

N=1000    Tiempo: 0.123456 s
```

---

## Notas