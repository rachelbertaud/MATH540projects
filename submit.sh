#!/bin/bash
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student
#SBATCH -N 1 
#SBATCH --ntasks-per-node=7
#SBATCH -t 00:05:00

#Record the node we ran on
echo "Job ran on: $SLURM_NODELIST"

#Load modules
module load mpi/openmpi/gcc/4.1.6

#clean
make clean

#Build executables
make gaussSeidelP
make runGaussSeidelP
