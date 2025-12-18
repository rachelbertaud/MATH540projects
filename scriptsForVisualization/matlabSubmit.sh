#!/bin/bash
#SBATCH -n 1
#SBATCH -t 01:00:00
#SBATCH -J project2vis
#SBATCH -o slurm.%j.out
#SBATCH -e slurm.%j.err
#SBATCH -A math440_fall2025_eileenrmartin
#SBATCH -p student

#this whole code, including submission inputs, was referenced from the rc docs on submitting a matlab job to Wendian. When i try to submit via an itneractive session, it takes an unreasonably long about of time on a single node to do anything (as of 12/17/2025), and matlab did not even load after 10 minutes. Thus, this slurm submission script was only editted for accuracy up to the module load. The matlab code itself was editted and built on a separate computer, and that computer produced the visualized that is uploaded into github, using the data made on the HPC.

# load the Matlab module
module load apps/matlab/2024a
# run your job
matlab -nodisplay -nodesktop -r "run ./scriptForVisualization/project2Vis.m ; quit"
