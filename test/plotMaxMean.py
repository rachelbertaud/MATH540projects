import numpy as np
import matplotlib.pyplot as plt
import sys

# call this like python plotMaxMean.py 0 
# using 0 for static results, 1 for dynamic results, and 2 for guided results

parCode = int(sys.argv[1])
parNames = ['static','dynamic','guided']
thisParType = parNames[parCode]
inFileName = 'results/means_maxs_'+str(parCode)+'.txt'

# use this figName variable as the path where you will save the figures with your resulting histograms
maxFigName = 'writeup/fig/maxs.png'
meanFigName = 'writeup/fig/means.png'

# read the means and maxs
meansMaxs = np.loadtxt(inFileName,skiprows=1)
means = meansMaxs[:,0]
maxs = meansMaxs[:,1]

# --------your code here for histogram of means--------
<<<<<<< HEAD
counts, bins = np.histogram(means,bins='auto')
=======
counts, bins = np.histogram(means, bins=10000)
>>>>>>> refs/remotes/origin/main
plt.stairs(counts, bins)
plt.title("Title")
plt.xlabel("")
plt.ylabel("")
plt.savefig(meanFigName)

plt.clf()

# ---------your code here for histogram of maxs--------
counts, bins = np.histogram(maxs, bins='auto')
plt.stairs(counts, bins)
plt.title("Title")
plt.xlabel("")
plt.ylabel("")
plt.savefig(maxFigName)
