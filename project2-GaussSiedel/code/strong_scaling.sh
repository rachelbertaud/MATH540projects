#!/bin/bash
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student
#SBATCH -N 1 
#SBATCH --ntasks-per-node=32
#SBATCH -t 00:05:00

#Record the node we ran on
echo "Job ran on: $SLURM_NODELIST"

#Load modules
module load mpi/openmpi/gcc/4.1.6

#Run code with 1, 2, 4, 8, 16, and 32 processors
make clean
make gaussSeidelP

for nthr in 1 2 4 8 16 32; do
	echo "Running GaussSeidelP with $nthr processes and 512 unknowns"
	mpirun -np $nthr obj/gaussSeidelP 512 1.0
done
