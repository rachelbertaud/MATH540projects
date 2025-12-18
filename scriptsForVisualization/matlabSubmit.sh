#!/bin/bash
#SBATCH -n 1
#SBATCH -t 01:00:00
#SBATCH -J project2vis
#SBATCH -o slurm.%j.out
#SBATCH -e slurm.%j.err
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student

#this whole code, including submission inputs, was referenced from the rc docs on submitting a matlab job to Wendian. 

# load the Matlab module
module load apps/matlab/2024a
# run your job
cd $PWD
cd scriptsForVisualization

matlab -nodisplay -nodesktop -r "run ./project2Vis.m ; quit"
