#!/bin/bash
#SBATCH --job-name=heat_cube
#SBATCH --output=output.txt
#SBATCH --open-mode=append
#SBATCH --ntasks=1
#SBATCH --time=00:10:00
#SBATCH --partition=kura

# Configuración de valores estándar en caso de no ser dados por el usuario
# El formato es: VARIABLE=${argumento:-valor_estándar}
THREADS=${1:-8}       # Estándar: THREADS = 8
N=${2:-100}           # Estándar: N = 100

export OMP_NUM_THREADS=$THREADS
export OMP_PROC_BIND=true       # Estos export previenen la migración de hilos entre CPU's
export OMP_PLACES=cores         # en Kabré, así permanecen fijos en su respectivo núcleo físico

srun ./main $N $THREADS
