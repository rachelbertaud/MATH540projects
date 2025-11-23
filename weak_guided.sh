#!/bin/bash
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student
#SBATCH -p student
#SBATCH -t 00:10:00
#SBATCH --ntasks-per-node=32
#SBATCH -N 1


# In this file you will write your weak scalability test that increases the number of
# temperature values tested in the suite proportionate to the number of threads for
# 1, 2, 4, 8, 16 and 32 threads. This will be run with guided scheduling.


#Say what test it is
echo "Running guided weak scaling test"

#Record the node that we ran on
echo "Job ran on: $SLURM_NODELIST"

#Purge modules then load gcc default version
module purge 
module load mpi/openmpi/gcc

#Build.
make buildPointSim

#Loop over number of threads and run for each
echo "$( date ): Start loop"
ntempperthread=4
for nthr in 1 2 4 8 16 32; do
  export OMP_NUM_THREADS=$nthr
  echo "---------------------------------------------"
  echo "Run pointSim with $OMP_NUM_THREADS threads"
  ntemp=$(( $nthr * $ntempperthread ))
  obj/pointSim 4*$nthr 3 2
  echo "---------------------------------------------"
done
echo "$( date ): End loop"
