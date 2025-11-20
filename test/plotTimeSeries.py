import numpy as np
import matplotlib.pyplot as plt
import sys

# You will write this script to read your results from 
# call this like python plotTimeSeries.py 0 nSims
# using 0 for static results, 1 for dynamic results, and 2 for guided results

parCode = int(sys.argv[1])
parNames = ['static','dynamic','guided']
thisParType = parNames[parCode]
# use this figName variable as the path where you will save the figure with your resulting time series
figName = 'results/'+thisParType+'_timeSeries.png'

# look in makefile, 50 is number of time steps per simulation
nTimeSteps = int(sys.argv[2])

# look through the results directory and count how many files 
resultsPath = 'results/'
import os
listOfAllResults = os.listdir(resultsPath)
relevantFiles = [] # create empty list
for file in listOfAllResults:
    if (file[:11] == 'timeseries_') and (file[-6:] == '_'+str(parCode)+'.txt'):
        relevantFiles.append(file)
nSims = len(relevantFiles)

times = np.zeros(nTimeSteps,dtype=np.float32)
for i in range(nSims):
    # ------------YOUR CODE HERE for each time step--------------
    
    # combines into full path, ex: results/timeseries_0_0.txt
    path = os.path.join(resultsPath, relevantFiles[i])

    # read file path and skip first 3 lines, and make content reads the rest of file.
    with open(path, 'r') as f:
        for _ in range(3):  # skip first 3 lines
            next(f)
        content = f.read()

    # split data by comma
    temp_strings = content.split(',')

    # remove whitespace and extra commas
    clean_strings = [x.strip() for x in temp_strings if x.strip() != '']

    # convert string to float
    temps = [float(x) for x in clean_strings]
 
    # makes list of integers of length temps
    times = np.arange(len(temps))
    
    # Plot only up to nTimeSteps
    plt.plot(times[:nTimeSteps], temps[:nTimeSteps], linewidth=1)
    
# ---------your code here to set labels, title, and save fig
plt.title("Title")
plt.xlabel("")
plt.ylabel("")
plt.savefig(figName)

