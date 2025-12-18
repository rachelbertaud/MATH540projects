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
# run our job

#make sure we are in the right directory
cd $PWD
cd code/scriptsForVisualization

#run our matlab code
matlab -nodisplay -nodesktop -r "run ./project2Vis.m ; quit"
