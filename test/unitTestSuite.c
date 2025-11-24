#include <stdio.h>
#include <math.h>
#include "../code/material.h"
#include "../code/suite.h"
#include "../code/simulation.h"
#include <stdlib.h>
#include "../code/checkPt.h"
#include <omp.h>
//lol

// setting up and testing the intialization of the suites
int setup(material *aMaterial, suite *thisSuite){

	int flag;
	int Nx = 200;
	int Ny = 300;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;

	flag = initMaterial(aMaterial,Nx,Ny,dx,dy,alpha);

	int nSteps = 30;
	// setup the simulation

    float minSrcTemp = 10;
    float maxSrcTemp = 100;

    float minBdryval = 0.1;
    float maxBdryval = 10;

    int nBdryval = 3;
    int nsrctemp = 4; 

    float dt = 0.1; 

    int srcidxY = 2; 

    int minSrcIdxX = 10; 
    int maxSrcIdxX = 12;
  
	double tolerance = 1e-5;
	
	flag = initializeSuite(thisSuite, aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp, dt,  srcidxY, 1, 1); 



	if(thisSuite->nSteps != nSteps){
	     printf("ERROR in number of steps initialization \n");
    } 

	if( fabs(thisSuite->minBdryVal - minBdryval) > tolerance){
		printf("ERROR in min. boundary value initialization: %.10f \n", abs(thisSuite->minBdryVal - minBdryval) );
	} 

	if( fabs(thisSuite->maxBdryVal - maxBdryval) > tolerance){
		printf("ERROR in max. boundary value initialization: %.10f \n", abs(thisSuite->maxBdryVal - maxBdryval) );
    } 

	if( thisSuite->minSrcIdxX != minSrcIdxX){
		printf("ERROR in min src index x initialization \n");
	} 
	
	if( thisSuite->maxSrcIdxX != maxSrcIdxX){
		printf("ERROR in max src index x initialization \n");
	} 
	
	 if( fabs(thisSuite->minSrcTemp - minSrcTemp) > tolerance){
	    printf("ERROR in min. source temp initialization: %.10f \n", abs(thisSuite->minSrcTemp - minSrcTemp) );
    } 

	if( fabs(thisSuite->maxSrcTemp - maxSrcTemp) > tolerance){
		printf("ERROR in max. source temp initialization: %.10f \n", abs(thisSuite->maxSrcTemp - maxSrcTemp));
	} 

	if( thisSuite->nSrcTemps != nsrctemp){
		printf("ERROR in num. of source temps initialization \n");
	}
	
	if( thisSuite->nBdryVals != nBdryval){
        printf("ERROR in num. boundary value initialization \n");
	}

	if( fabs(thisSuite->dt - dt) > tolerance ){
        printf("ERROR in dt initialization: %.10f \n", fabs(thisSuite->dt - dt) > (5*10^(-3)));
	}
	
       
	if( thisSuite->srcIdxY != srcidxY){
		printf("ERROR in src index y initialization \n");
	} 

	return flag;
}

	


// Check the testing values of bdryvals, srcIdx, and srcTemp for each simulation
int suite_valueChecks(){
	material aMaterial;
    suite thisSuite;

	int flag = setup(&aMaterial, &thisSuite);

	if (flag > 0) {
		printf("ERROR IN SETUP \n");
		return 0;
	}

	
	
	int i = 0;
	while (i < thisSuite.nSims) {
		printf("---------------------------------------- \n");
		printf("Simulation number %d \n", i+1);
		printf("combination (bdryval): %.2f \n", thisSuite.bdryVal[i]);
		printf("combination (srcIdx): %.2d \n", thisSuite.srcIdxX[i]);
		printf("combination (srcTemp): %.2f \n", thisSuite.srcTemp[i]);
		printf("---------------------------------------- \n");
		i +=1;
	}

	double tolerance = 1e-5;

	for (int i = 0; i < thisSuite.nSims; i++) {
        for (int j = i + 1; j < thisSuite.nSims; j++) {

            int bdryCheck = 0;
			if (fabs(thisSuite.bdryVal[i] - thisSuite.bdryVal[j]) < tolerance) {
				bdryCheck = 1;
			}
			
            int srcIdxCheck = 0;
			if (thisSuite.srcIdxX[i] == thisSuite.srcIdxX[j]) {
				srcIdxCheck = 1;
			}

            int srcTempCheck = 0;
			if (fabs(thisSuite.srcTemp[i] - thisSuite.srcTemp[j]) < tolerance) {
				srcTempCheck = 1;
			}

            if ((bdryCheck==1) && (srcIdxCheck==1) && (srcTempCheck==1)) {
                printf("ERROR: DUPLICATION FOUND \n");
                printf("   bdryVal = %f, srcIdx = %d, srcTemp = %f\n", thisSuite.bdryVal[i], thisSuite.srcIdxX[i], thisSuite.srcTemp[i]);
                flag += 1;
            }
        }
    }
	
	return flag;
};

int suite_noSourceTemp(float temp_check){

	material aMaterial;
        suite thisSuite;

	int flag = setup(&aMaterial, &thisSuite);

	if (flag > 0) {
		printf("ERROR IN SETUP \n");
		return 0;
	}

	//Reset needed values for this test to 1, 1, and 1, so that the source temp will be 1, the boundary value will be 1, and there is only one combination
	
	thisSuite.srcTemp[0] = temp_check;
	thisSuite.bdryVal[0] = temp_check;
	flag = wholeSimulation(&thisSuite, 0, &thisSuite.meanTemp[0], &thisSuite.maxTemp[0], 0);
        
	if(thisSuite.meanTemp[0] || thisSuite.maxTemp[0] != temp_check){
	printf("Error in simulation!");
	}
	//printf("Mean Temp of Simulation: %f \n", thisSuite.meanTemp[0]);
       // printf("Max Temp of Simulation: %f \n", thisSuite.maxTemp[0]);
	return 0;
};


int suite_max_source_check(){


        material aMaterial;
        suite thisSuite;

        int flag = setup(&aMaterial, &thisSuite);
        flag = wholeSimulation(&thisSuite, 0, &thisSuite.meanTemp[0], &thisSuite.maxTemp[0],0);
	if(thisSuite.srcTemp[0] != thisSuite.maxTemp[0]){
		printf("Error in heat distribution! \n");
}
	return 0;
};

int main(){
    	int flag;
	flag = suite_valueChecks();
	if(flag != 0){ printf("ERROR in value checks \n"); }
	flag = 0;
	flag = suite_noSourceTemp(0);
	if(flag != 0){ printf("ERROR in no source temp \n"); }
        flag = 0;
        flag = suite_max_source_check();
        if(flag != 0){ printf("ERROR in checking between max and source temp \n"); }
}


