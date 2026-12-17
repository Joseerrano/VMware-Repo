#!/bin/bash
#SBATCH --job-name=shearsort
#SBATCH --output=shear_%j.out
#SBATCH --ntasks=1
#SBATCH --time=00:10:00
#SBATCH --partition=kura

module load gcc

THREADS=$1
N=$2
MODE=$3

export OMP_NUM_THREADS=$THREADS


if [ "$MODE" = "parallel" ]; then
    ./shear $N
else
    ./shear_serial $N
fi

