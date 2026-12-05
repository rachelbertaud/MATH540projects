import numpy as np
import matplotlib.pyplot as plt
import sys

# create numpy arrays of the data
x = np.array([1, 2, 4, 8, 16, 32])
dynamic = np.array([5.848939, 3.953001, 3.019929, 2.625036, 2.394338, 2.312428])
guided = np.array([5.834286, 3.785506, 2.925246, 2.560177, 2.388775, 2.320640])
static = np.array([6.238583, 3.781677, 2.911202, 2.561195, 2.377661, 2.295986])

# create the plot
plt.figure()
plt.loglog(x, dynamic, marker='o', label='Dynamic') #used for log10 scale
plt.loglog(x, static, marker='o', label='Static')
plt.loglog(x, guided, marker='o', label='Guided')
plt.title("Scheduling Type vs. Time")
plt.xlabel("Number of Threads")
plt.ylabel("Time (Seconds)")
plt.legend()
plt.savefig('writeup/fig/scalability.png')

# find efficiency by dividing the time for one thread by the time of the other threads multiplied by an equivalent amount of work
dynamicEff = dynamic[0] / (x * dynamic)
guidedEff = guided[0] / (x * guided)
staticEff = static[0] / (x * static)

# create the plot
plt.figure()
plt.loglog(x, dynamicEff, marker='o', label='Dynamic') # used for log10 scale
plt.loglog(x, staticEff, marker='o', label='Static')
plt.loglog(x, guidedEff, marker='o', label='Guided')
plt.title("Scheduling Type vs. Efficiency")
plt.xlabel("Number of Threads")
plt.ylabel("Efficiency")
plt.legend()
plt.savefig('writeup/fig/efficiency.png')
