#!/bin/bash
#SBATCH --job-name=strassen
#SBATCH --output=output.txt
#SBATCH --cpus-per-task=16
#SBATCH --ntasks=1
#SBATCH --time=00:10:00
#SBATCH --partition=kura

THREADS=$1
N=$2
MODE=$3

export OMP_NUM_THREADS=$THREADS

make clean

if [ "$MODE" = "parallel" ]; then
    make parallel
else
    make serial
fi

if [ -n "$FILEA" ] && [ -n "$FILEB" ]; then
    srun ./strassen $N $FILEA $FILEB
else
    srun ./strassen $N
fi
