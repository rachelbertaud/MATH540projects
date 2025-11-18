#include <stdio.h>
#include <math.h>
#include "../code/material.h"
#include "../code/suite.h"
//lol

// testing the intialization of the suites
int suite_int(suite *thisSuite, material *aMaterial){
	// setup the material
	int Nx = 8;
	int Ny = 10;
	float dx = 0.7;
	float dy = 0.6;
	float alpha = 0.5;
	int flag = initMaterial(aMaterial,Nx,Ny,dx,dy,alpha);

  int nSteps = 30;
	// setup the simulation

  int minSrcTemp = 10;
  int maxSrcTemp = 100;

  int minBdryval = 0.1;
  int maxBdryval = 10;

  int nBdryval = 3;
  int nsrctemp = 3; 

  int dt = 0.1; 

  int srcidxY = 2; 

  int minSrcIdxX = 0; 
  int maxSrcIdxX = 2;

	
	flag = initalizeSuite(thisSuite, aMaterial, nSteps, minBdryval, maxBdryval, nBdryval, minSrcIdxX, maxSrcIdxX, minSecTemp, maxSrcTemp, maxSrcTemp, nsrctemp, dt,  srcidxy, 1, 1); ;

  if(thisSuite->minSrcTemp != minSrcTemp){
    printf("ERROR in min source temp initialization \n");
      } 
  
	free(thisSuite);
    free(aMaterial);
	thisSuite = NULL;
    aMaterial = NULL;
	return 0;
};


int main(){
	int flag;
	material aMaterial; 
	suite testSuite; 
	flag = suite_int(&testSuite, &aMaterial); 
	if(flag){ printf("ERROR in test setup \n"); }
}
