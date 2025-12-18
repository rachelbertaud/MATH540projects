#this code heavily references plotMaxMean.py from project 1 (project-1-gunnar)

import numpy as np
import matplotlib.pyplot as plt
import sys

# call this like python plotMaxMean.py 0 
# using 0 for static results, 1 for dynamic results, and 2 for guided results

inFileName = 'results/error.txt'

# use this figName variable as the path where you will save the figures with your resulting histograms
FigName = 'writeup/images/error.png'

error = np.loadtxt(inFileName,skiprows=1)
domain_length = len(error)
iters = range(domain_length)
plt.semilogy(iters, error)
plt.xlabel("Iteration Number")
plt.ylabel("Log of Norm 2 Error")
plt.title("Norm 2 Error of Approximation using Gauss-Seidel in Parallel with 4 Processors") 
plt.savefig(FigName)
