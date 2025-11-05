#!/bin/bash
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student
#-----------missing stuff here---------------



# In this file you will write your weak scalability test that increases the number of
# temperature values tested in the suite proportionate to the number of threads for
# 1, 2, 4, 8, 16 and 32 threads. This will be run with dynamic scheduling.


#Say what test it is
echo "Running dynamic weak scaling test"

#Record the node that we ran on
#-----------missing stuff here---------------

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
  # ----------missing call to run code---------
  echo "---------------------------------------------"
done
echo "$( date ): End loop"
