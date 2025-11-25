#include <stdio.h>
#include <math.h>
#include "../code/material.h"
#include "../code/suite.h"
#include "../code/simulation.h"
#include <stdlib.h>
#include "../code/checkPt.h"
#include <omp.h>
//lol

// setting up suite for further use
int setup(material *aMaterial, suite *thisSuite){

	// initialize variables
	int flag = 0;
	int Nx = 200;
	int Ny = 300;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;

	// initialize materials
	int initMatFlag = initMaterial(aMaterial,Nx,Ny,dx,dy,alpha);
	if(initMatFlag){
		printf("WARNING: Error in initalizing material in setup! \n");
		flag += initMatFlag;
	}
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

 	int initSuiteFlag = initializeSuite(thisSuite, aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp, dt, srcidxY, 1,1); // initialize suite
	if (initSuiteFlag){
		printf("WARNING: Error in suite init. during setup! \n");
		flag += 1;	
	}
	return 0;
};

// This function tests the initialization of the suite. We define values, initalize the suite, then compare the initialized suite value to the value we initialized it with! This way, we are looking at two different memeory addresses to see whether they match in the two independent cases.
int suite_init_test(){

	// initialize material and suite
        material aMaterial;
	suite thisSuite;

        int flag = 0;
        int Nx = 200;
        int Ny = 300;
        float dx = 0.7;
        float dy = 0.6;
        float alpha = 0.5;
 
        int initMatFlag = initMaterial(&aMaterial,Nx,Ny,dx,dy,alpha);
        if(initMatFlag){
                printf("WARNING: Error in initalizing material in setup in suite init! \n");
                flag += initMatFlag;
        }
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
        

        int initSuiteFlag = initializeSuite(&thisSuite, &aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp,         dt,  srcidxY, 1, 1);

	double tolerance = 1e-5;
	
 	// error checking
	if (initSuiteFlag){
		printf("WARNING: Error in initalizing suite during suite init test! \n");
		flag += initSuiteFlag;
	}


	if(thisSuite.nSteps != nSteps){
	     printf("ERROR in number of steps initialization \n");
    	     flag ++;
	} 

	if( fabs(thisSuite.minBdryVal - minBdryval) > tolerance){
		printf("ERROR in min. boundary value initialization: %.10f \n", abs(thisSuite.minBdryVal - minBdryval) );
		flag ++;
	} 

	if( fabs(thisSuite.maxBdryVal - maxBdryval) > tolerance){
		printf("ERROR in max. boundary value initialization: %.10f \n", abs(thisSuite.maxBdryVal - maxBdryval) );
    		flag ++;
	} 

	if( thisSuite.minSrcIdxX != minSrcIdxX){
		printf("ERROR in min src index x initialization \n");
		flag ++;
	} 
	
	if( thisSuite.maxSrcIdxX != maxSrcIdxX){
		printf("ERROR in max src index x initialization \n");
		flag ++;
	} 
	
	 if( fabs(thisSuite.minSrcTemp - minSrcTemp) > tolerance){
	    	printf("ERROR in min. source temp initialization: %.10f \n", abs(thisSuite.minSrcTemp - minSrcTemp) );
    		flag ++;
	} 

	if( fabs(thisSuite.maxSrcTemp - maxSrcTemp) > tolerance){
		printf("ERROR in max. source temp initialization: %.10f \n", abs(thisSuite.maxSrcTemp - maxSrcTemp));
		flag ++;
	} 

	if( thisSuite.nSrcTemps != nsrctemp){
		printf("ERROR in num. of source temps initialization \n");
		flag ++;
	}
	
	if( thisSuite.nBdryVals != nBdryval){
        	printf("ERROR in num. boundary value initialization \n");
		flag ++;
	}

	if( fabs(thisSuite.dt - dt) > tolerance ){
        	printf("ERROR in dt initialization: %.10f \n", fabs(thisSuite.dt - dt) > (5*10^(-3)));
		flag ++;
	}
	
       
	if( thisSuite.srcIdxY != srcidxY){
		printf("ERROR in src index y initialization \n");
		flag ++;
	} 

	return flag;
}

	


// Check the testing values of bdryvals, srcIdx, and srcTemp for each simulation and running a test to make sure that we are not passing the same combination in more than once.
int suite_valueChecks(){
	material aMaterial;
    	suite thisSuite;
	
	int flag = 0;
	int setupflag = setup(&aMaterial, &thisSuite);
	
	if (setupflag) {
		printf("WARNING: Error during setup for value checks! \n");
		flag += setupflag; 
	}

	
	
//	int i = 0;
//	while (i < thisSuite.nSims) {
//		printf("---------------------------------------- \n");
//		printf("Simulation number %d \n", i+1);
//		printf("combination (bdryval): %.2f \n", thisSuite.bdryVal[i]);
//		printf("combination (srcIdx): %.2d \n", thisSuite.srcIdxX[i]);
///		printf("combination (srcTemp): %.2f \n", thisSuite.srcTemp[i]);
//		printf("---------------------------------------- \n");
//		i +=1;
//	}

	double tolerance = 1e-5;

	// iterate through all simuklations and make sure there are no duplicates
	for (int i = 0; i < thisSuite.nSims; i++) {
        	for (int j = i + 1; j < thisSuite.nSims; j++) {

			// cehck for duplicates (1 if same, 0 if different)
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

			// comparison (if all 1's, duplicate is found)
            if ((bdryCheck==1) && (srcIdxCheck==1) && (srcTempCheck==1)) {
                printf("ERROR: DUPLICATION FOUND \n");
                printf("   bdryVal = %f, srcIdx = %d, srcTemp = %f\n", thisSuite.bdryVal[i], thisSuite.srcIdxX[i], thisSuite.srcTemp[i]);
                flag += 1;
            }
        }
    }
	
	return flag;
};

//This test looks at our heat equation. If we initialize the source temperature and the boundary values to all be the same, then our derivatives are zero, and there should be no change in the cell values over time. We check this by using hte max and mean temperature values, which should be the same value as the source/boundary value.
int suite_noSourceTemp(float temp_check){

	material aMaterial;
        suite thisSuite;

	int flag = 0;
        int setupflag = setup(&aMaterial, &thisSuite);
        float tolerance = 1e-5;
 
        if (setupflag) {
                printf("WARNING: Error during setup for no source temp! \n");
                flag += setupflag;
        }

	//Reset needed values for this test to 1, 1, and 1, so that the source temp will be 1, the boundary value will be 1, and there is only one combination
	
	thisSuite.srcTemp[0] = temp_check;
	thisSuite.bdryVal[0] = temp_check;
	int wholeSimFlag = wholeSimulation(&thisSuite, 0, &thisSuite.meanTemp[0], &thisSuite.maxTemp[0], 0);
	
	if (wholeSimFlag) {
		printf("WARNING: Error in whole sim during no source temp! \n");
		flag += wholeSimFlag;
	}        

	// check if mean or max temps are not the source temp
	if(fabs(thisSuite.meanTemp[0] - temp_check) || fabs(thisSuite.maxTemp[0] - temp_check) > tolerance){
		printf("WARNING: Error in simulation! Temperatures are not the same during no source check!  \n");
		flag ++;
	}
	//printf("Mean Temp of Simulation: %f \n", thisSuite.meanTemp[0]);
       // printf("Max Temp of Simulation: %f \n", thisSuite.maxTemp[0]);
	return flag;
};

//This test makes sure that we are never increasing in heat! Since we are only diffusing, the maximum value across each simulation should be the source temperature, otherwise there is an input of heat that we are not accounting for! 
//
//Thus, we verify in this test that the maximum value output during the simulation is roughly equivalent to the source temperature!
int suite_max_source_check(){

	int flag = 0;
	float tolerance = 1e-5;
        material aMaterial;
        suite thisSuite;

        int setupFlag = setup(&aMaterial, &thisSuite);
        if (setupFlag){
		printf("WARNING: Error in setup during max source check!! \n");
		flag += setupFlag;
	}

	int wholeSimFlag = wholeSimulation(&thisSuite, 0, &thisSuite.meanTemp[0], &thisSuite.maxTemp[0],0);
	if (wholeSimFlag) {
                printf("WARNING: Error in whole sim during max source check! \n");
                flag += wholeSimFlag;
        }

	// check if max temp is the source temp
	if(fabs(thisSuite.srcTemp[0] - thisSuite.maxTemp[0]) > tolerance){
		printf("WARNING: Error in heat distribution during max source check! \n");
		flag ++;
}
	return flag;
};



int main(){
	
	int num_tests_failed = 0;
	int num_tests_passed = 0;    	


	int initCheckFlag = suite_init_test();
	num_tests_failed += initCheckFlag;
	num_tests_passed += 13 - initCheckFlag;		

	int valChFlag = suite_valueChecks();
	num_tests_failed += valChFlag; 
	num_tests_passed += 36*36 - valChFlag;

	int srctFlag =  suite_noSourceTemp(0);	
	num_tests_failed += srctFlag;
	num_tests_passed += 3 - srctFlag;
	
        int mxsrcFlag = suite_max_source_check();
	num_tests_failed += mxsrcFlag;
	num_tests_passed += 3 - mxsrcFlag;

	printf("----SUITE UNIT TESTS----\n");
	printf("----------SUMMARY----------\n");
	printf("Tests passed: %d \n",num_tests_passed);
	printf("Tests failed: %d \n",num_tests_failed);

};


