#!/bin/bash
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student
#SBATCH -t 01:00:00
#SBATCH --ntasks-per-node=32
#SBATCH -N 1

#this code referenced the weak_dynamic.sh file of project one (project-01-gunnar)
echo "Running weak scaling test"

#Record the node we ran on 
echo "Job ran on : $SLURM_NODELIST"

#Purge and load necessary modules
module purge
module load mpi/openmpi/gcc

make clean
#Building what we need
make gaussSeidelP

echo "$( date ): Start loop" 
for nthr in 1 2 4 8 16 32; do
	export OMP_NUM_THREADS=$nthr
	M=$((8*$nthr))
	echo "--------------------------------------------------"
	echo "Running GaussSeidelP with $OMP_NUM_THREADS threads and $M globalData entires"
	obj/gaussSeidelP $M 1.0
	echo "--------------------------------------------------"
done 
echo "$( date ): End loop"
