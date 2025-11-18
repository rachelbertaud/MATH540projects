#include <stdio.h>
#include <math.h>
#include "../code/material.h"
#include "../code/suite.h"
#include <stdlib.h>
#include "../code/checkPt.h"

//lol

// testing the intialization of the suites
int suite_int(suite *thisSuite, material *aMaterial){
	// setup the material
	int Nx = 8;
	int Ny = 10;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;
int flag; 
	flag = initMaterial(aMaterial,Nx,Ny,dx,dy,alpha);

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
  
	
	flag = initializeSuite(thisSuite, aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSrcTemp, maxSrcTemp, nsrctemp, dt,  srcidxY, 1, 1); 

  if(thisSuite->minSrcTemp != minSrcTemp){
    printf("ERROR in min source temp initialization \n");
      } 
  
	free(thisSuite);
    free(aMaterial);
	thisSuite = NULL;
    aMaterial = NULL;
	return flag;
};


int main(){
        int flag;
	material aMaterial; 
	suite testSuite; 
	flag = suite_int(&testSuite, &aMaterial); 
	if(flag){ printf("ERROR in test setup \n"); }
}
