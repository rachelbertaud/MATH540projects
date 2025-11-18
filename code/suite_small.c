#include <stdlib.h>
#include <stdio.h>
#include <omp.h>
#include "material.h"
#include "simulation.h"
#include "checkPt.h"
#include "suite.h"

// setup to get space allocated for all arrays and track simulation metrics
// (be sure to check for valid source x indices given material parameters)
int initializeSuite(suite *thisSuite, material *thisMaterial, unsigned int nSteps, float minBdryVal, float maxBdryVal, unsigned int nBdryVals, unsigned int minSrcIdxX, unsigned int maxSrcIdxX, float minSrcTemp, float maxSrcTemp, unsigned int nSrcTemps, float dt, unsigned int srcIdxY, unsigned int xIDHist, unsigned int yIDHist){
	int flag = 0; // change to nonzer if issues encountered
	// attach suite to a material
	thisSuite->thisMaterial = thisMaterial;
	// record time step desired and number of time steps
	thisSuite->dt = dt;
	thisSuite->nSteps = nSteps;
	// record y index of source (constant for all simulations in suite
	thisSuite->srcIdxY = srcIdxY;
	// record info about boundary values
	thisSuite->minBdryVal = minBdryVal;
	thisSuite->maxBdryVal = maxBdryVal;
	thisSuite->nBdryVals = nBdryVals;
	// record info about source x index
	thisSuite->minSrcIdxX = minSrcIdxX;
	thisSuite->maxSrcIdxX = maxSrcIdxX;
	thisSuite->nSrcX = maxSrcIdxX - minSrcIdxX + 1;
	// check for valid source x indices compared to bounds of array
	if(maxSrcIdxX < minSrcIdxX){
		printf("WARNING: in initializeSuite, maxSrcIdxX must be >= minSrcIdxX \n");
		flag++;
	}
	if(maxSrcIdxX >= thisMaterial->Nx){
		printf("WARNING: in initializeSuite, maxSrcIdxX and minSrcIdxX must be < thisMaterials Nx value \n");
		flag++;
	}
	// record info about location (xIDHist col and yIDHist row) where time series of temperatures will be recorded
    thisSuite->xIDHist = xIDHist;
    thisSuite->yIDHist = yIDHist;
    if((xIDHist >= thisMaterial->Nx) || (yIDHist >= thisMaterial->Ny)){
    	printf("WARNING: in initializeSuite, bad location to record temperature history xIDHist, yIDHist \n");
    	flag++;
    }
	// record info about source temperatures
	thisSuite->minSrcTemp = minSrcTemp;
	thisSuite->maxSrcTemp = maxSrcTemp;
	thisSuite->nSrcTemps = nSrcTemps;
	if(maxSrcTemp < minSrcTemp){
		printf("WARNING: in initializeSuite, maxSrcTemp must be > minSrcTemp \n");
		flag++;
	} 
	if(minSrcTemp < 0){
		printf("WARNING: in initializeSuite, temperatures must be >=0 \n");
		flag++;
	}

	// calculate total number of simulations in suite
	thisSuite->nSims = nBdryVals * (thisSuite->nSrcX) * nSrcTemps; // total number of simulations in suite
	// allocate arrays to store boundary values, source x index, and source temperature for each simulation
	thisSuite->bdryVal = (float *)malloc((thisSuite->nSims) * sizeof(float));
	thisSuite->srcIdxX = (unsigned int *)malloc((thisSuite->nSims) * sizeof(unsigned int));
	thisSuite->srcTemp = (float *)malloc((thisSuite->nSims) * sizeof(float));
	if((thisSuite->bdryVal == NULL) || (thisSuite->srcIdxX == NULL) || (thisSuite->srcTemp == NULL)){
		printf("WARNING: bad allocation for suite bdryVal, srcIdxX or srcTemp arrays \n");
		flag++;
	}
	
	// fill arrays with info about conditions of each simulation	
	// ===========================YOUR CODE HERE========================================
	int i,j,k;
	int index = 0;
	for(i=0; i<nBdryVals; ++i){
		float bdry;
		if (nBdryVals == 1) {
			bdry = minBdryVal;
		} 
		else {
			bdry = minBdryVal + i * ((maxBdryVal-minBdryVal) / (nBdryVals-1)); // *****fill in here*****
		}
		for(j=0; j<(thisSuite->nSrcX); j++){
			unsigned int srcIdxX = minSrcIdxX + j; // ****fill in here****
			for(k=0; k<nSrcTemps; ++k){
				// calculate source temperature initially
				float temp;
				if (nSrcTemps == 1) {
					temp = minSrcTemp;
				} 
				else {
					temp = minSrcTemp + k * ((maxSrcTemp - minSrcTemp) / (nSrcTemps-1)); // ****fill in here*****
				}
				// fill bdryVal, srcIdxX and srcTemp arrays
				thisSuite->bdryVal[index] = bdry;
				thisSuite->srcIdxX[index] = srcIdxX;
				thisSuite->srcTemp[index] = temp;

				// move onto next simulation index
				index++;
			}
		}
	}	
	// allocate arrays to track mean and max temperratures (one value in each array per simulation)
	thisSuite->meanTemp = (float *)malloc((thisSuite->nSims) * sizeof(float));
	thisSuite->maxTemp = (float *)malloc((thisSuite->nSims) * sizeof(float));
	if((thisSuite->maxTemp == NULL) || (thisSuite->meanTemp == NULL)){
		printf("WARNING: bad allocation for suite meanTemp or maxTemp arrays\n");
		flag++;
	}
	
	return flag;
};
 
