#!/bin/bash
#SBATCH --job-name=n_body
#SBATCH --output=output.txt
#SBATCH --open-mode=append
#SBATCH --ntasks=5
#SBATCH --cpus-per-task=4
#SBATCH --nodes=1
#SBATCH --time=00:10:00
#SBATCH --partition=kura

# Configuración de valores estándar en caso de no ser dados por el usuario
# El formato es: VARIABLE=${argumento:-valor_estándar}
N_TASKS=${1:-5}         # Estándar Procesos MPI = 5
THREADS=${2:-4}         # Estándar Hilos OpenMP = 4
N=${3:-100}             # Estándar N = 100
ITERACIONES=${4:-100}   # Estándar ITERACIONES = 100
BANDERA_IMP=${5:-0}     # Estándar BANDERA_IMP = 0 (Desactivada)
BANDERA_INI=${6:-0}     # Estándar BANDERA_INI = 0 (Desactivada)

module load gcc/7.2.0
module load mpich/3.2.1-gcc-7.2.0

export OMP_NUM_THREADS=$THREADS
export OMP_PROC_BIND=true       # Estos export previenen la migración de hilos entre CPU's
export OMP_PLACES=cores         # en Kabré, así permanecen fijos en su respectivo núcleo físico

srun -n $N_TASKS ./cenatMD $N $ITERACIONES $BANDERA_IMP $BANDERA_INI

#  Ejemplo de carga y ejecución:
#  Versión #1 (Valores por defecto del programa):
#     sbatch n_body.slurm
#  Versión #2 (Valores específicos dados por el usuario):
#     sbatch n_body.slurm 5 3 100 100 1 1