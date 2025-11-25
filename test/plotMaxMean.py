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
maxFigName = 'writeup/fig/maxs'+str(parCode)+'.png'
meanFigName = 'writeup/fig/means'+str(parCode)+'.png'

# read the means and maxs
meansMaxs = np.loadtxt(inFileName,skiprows=1)
means = meansMaxs[:,0]
maxs = meansMaxs[:,1]

# --------your code here for histogram of means--------
counts, bins = np.histogram(means,bins='auto') # initialize counts and bins for the graph
plt.stairs(counts, bins) # create plot
plt.title("Histogram of Mean Distribution for Scheduling "+str(thisParType))
plt.xlabel("Value of Mean")
plt.ylabel("Number of Instances")
plt.savefig(meanFigName)

plt.clf() # clears figure 

# ---------your code here for histogram of maxs--------
counts, bins = np.histogram(maxs, bins='auto') # initialize counts and bins for the graph
plt.stairs(counts, bins) # create plot
plt.title("Histogram of Max Distribution for Scheduling "+str(thisParType))
plt.xlabel("Value of Max")
plt.ylabel("Number of Instances")
plt.savefig(maxFigName)
