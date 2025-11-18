#include <stdio.h>
#include <math.h>
#include "../code/material.h"
#include "../code/suite.h"
#include <stdlib.h>
#include "../code/checkPt.h"

//lol

// testing the intialization of the suites
int suite_int(){
	material aMaterial;
        suite thisSuite;
        // setup the material
	int Nx = 200;
	int Ny = 300;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;
        
        int flag; 
	flag = initMaterial(&aMaterial,Nx,Ny,dx,dy,alpha);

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
	flag = initializeSuite(&thisSuite, &aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp, dt,  srcidxY, 1, 1); 

	    if(thisSuite.nSteps != nSteps){
	     printf("ERROR in number of steps initialization \n");
        } 

	    if( fabs(thisSuite.minBdryVal - minBdryval) > tolerance){
	     printf("ERROR in min. boundary value initialization: %.10f \n", abs(thisSuite.minBdryVal - minBdryval) );
        } 

		if( fabs(thisSuite.maxBdryVal - maxBdryval) > tolerance){
	     printf("ERROR in max. boundary value initialization: %.10f \n", abs(thisSuite.maxBdryVal - maxBdryval) );
        } 

		if( thisSuite.minSrcIdxX != minSrcIdxX){
			printf("ERROR in min src index x initialization \n");
		} 
	
		if( thisSuite.maxSrcIdxX != maxSrcIdxX){
			printf("ERROR in max src index x initialization \n");
		} 
	
	 	if( fabs(thisSuite.minSrcTemp - minSrcTemp) > tolerance){
	     printf("ERROR in min. source temp initialization: %.10f \n", abs(thisSuite.minSrcTemp - minSrcTemp) );
        } 

	   if( fabs(thisSuite.maxSrcTemp - maxSrcTemp) > tolerance){
	     printf("ERROR in max. source temp initialization: %.10f \n", abs(thisSuite.maxSrcTemp - maxSrcTemp));
        } 

		if( thisSuite.nSrcTemps != nsrctemp){
         printf("ERROR in num. of source temps initialization \n");
		}
	
		if( thisSuite.nBdryVals != nBdryval){
         printf("ERROR in num. boundary value initialization \n");
		}

		if( fabs(thisSuite.dt - dt) > tolerance ){
         printf("ERROR in dt initialization: %.10f \n", fabs(thisSuite.dt - dt) > (5*10^(-3)));
		}
	
       
		if( thisSuite.srcIdxY != srcidxY){
		     printf("ERROR in src index y initialization \n");
	    } 

  
	return flag;
};



// Check the testing values of bdryvals, srcIdx, and srcTemp for each simulation
int suite_valueChecks(){
	material bMaterial;
        suite bthisSuite;
        // setup the material
	int Nx = 8;
	int Ny = 10;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;
        
        int flag; 
	flag = initMaterial(&bMaterial,Nx,Ny,dx,dy,alpha);

        int nSteps = 30;
	// setup the simulation

        float minSrcTemp = 10;
        float maxSrcTemp = 100;

        float minBdryval = 0.1;
        float maxBdryval = 10;

        int nBdryval = 3;
        int nsrctemp = 3; 

        float dt = 0.1; 

        int srcidxY = 2; 

        int minSrcIdxX = 0; 
        int maxSrcIdxX = 2;
  
		double tolerance = 1e-5;
	flag = initializeSuite(&bthisSuite, &bMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp, dt,  srcidxY, 1, 1); 

	int i = 0;
	while (i < bthisSuite.nSims) {
		printf("combination (bdryval): %f \n", bthisSuite.bdryVal[i]);
		printf("combination (srcIdx): %f \n", bthisSuite.srcIdxX[i]);
		printf("combination (srcTemp): %f \n", bthisSuite.srcTemp[i]);
		i +=1;
	}


  
	return flag;
};




int main(){
        int flag;
	flag = suite_int(); 
	if(flag != 0){ printf("ERROR in test setup \n"); }
	flag = 0;
	flag = suite_valueChecks();
	if(flag != 0){ printf("ERROR in value setup \n"); }
}
