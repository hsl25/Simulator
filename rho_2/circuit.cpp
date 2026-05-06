/*
 *         File: circuit.c
 *       Author: Steve Gunn
 *      License: MIT License
 *         Date: 27th October 2018
 *  Description: Implementation for modified nodal analysis on a circuit containing 
 *               voltage sources, current sources and resistors.
 */

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

#include "circuit.hpp"

// Default
Circuit::Circuit() {}

Circuit Circuit::createCircuitFromFile(const char *filename) {
	
	// Circuit Constructor 
	Circuit c;
	Component p;
	FILE *fPtr;
	
	/* Try to open the file */
	fPtr = fopen(filename, "r");
	if (!fPtr) { fprintf(stderr, "Could not open file: %s\n", filename); exit(EXIT_FAILURE); }

	/* Read the netlist to find out how many components there are */
	while(fscanf(fPtr, "%s %u %u %lf", p.name, &p.n1, &p.n2, &p.value) == 4) c.nC++; 
	
	// c.comp = (Component *)malloc(c.nC*sizeof(Component));
	c.comp.reserve(c.nC);
	c.comp.resize(c.nC);

	/* Do another pass to read in the components */
	rewind(fPtr);
		
	for(c.nC=0; fscanf(fPtr, "%s %u %u %lf", c.comp[c.nC].name, &c.comp[c.nC].n1, &c.comp[c.nC].n2, &c.comp[c.nC].value) == 4; c.nC++) {

		switch(c.comp[c.nC].name[0]) {
			case 'R': c.nR++; c.comp[c.nC].type = resistor; break;
			case 'V': c.nV++; c.comp[c.nC].type = voltage; break;
			case 'I': c.nI++; c.comp[c.nC].type = current; break;
			default: fprintf(stderr, "Unknown component on line %u in file %s.\n", c.nC + 1, filename); exit(EXIT_FAILURE);
		}
		if (c.comp[c.nC].n1 > c.nN) c.nN = c.comp[c.nC].n1;
		if (c.comp[c.nC].n2 > c.nN) c.nN = c.comp[c.nC].n2;
	}

	c.nN++; /* Node labelling is zero based so add one to get total number of nodes. */
	fclose(fPtr);
	return c;
}

Vector solveLinearSystem(Matrix A, Vector b) {
	/* Note: This function overwrites the contents of A and b. */
	unsigned int i;
	unsigned int j, k;
	double mult, sum;
	Vector x(A.cols);

	/* reduce to upper triangular form */
	for (i=0; i<A.rows-1; i++)
		for (j=i+1; j<A.rows; j++) {   
			mult = -A.elements[j][i]/A.elements[i][i];
			for (k=i; k<A.cols; k++)
				A.elements[j][k] += mult*A.elements[i][k];
			b.elements[j] += mult*b.elements[i];
		}
	/* back substitute to find Vector x */
	for (i=A.rows; i-- > 0;) {
		for (j=i+1, sum = 0.0; j<A.cols; j++)
			sum += A.elements[i][j] * x.elements[j];
		x.elements[i] = (b.elements[i] - sum)/A.elements[i][i];
	}
	return x;
}

void Circuit::analyseCircuit() {
	int n1, n2, i, cV;
	double value, g;

	/* Initialise matrices and vectors and zero elements */
	Matrix A(nN + nV, nN + nV);
	Vector Z(nN + nV), X(0);
	
	/* Build nodal analysis equations */
	for(i=0, cV=0; i<nC; i++) {
		n1 = comp[i].n1;
		n2 = comp[i].n2;
		value = comp[i].value;
		switch (comp[i].type) {
			case resistor: 
				g = 1.0/value;
				A.elements[n1][n2] -= g;
				A.elements[n2][n1] -= g;
				A.elements[n1][n1] += g;
				A.elements[n2][n2] += g;	
			break;
			case voltage: 
				A.elements[n1][cV + nN] = A.elements[cV + nN][n1] = 1.0;                
				A.elements[n2][cV + nN] = A.elements[cV + nN][n2] = -1.0;
				Z.elements[cV + nN] = -value;
				cV++;
			break;
			case current: 
				Z.elements[n1] -= value;
				Z.elements[n2] += value;
			break;
		}
	}
	

	/* Node 0 is ground and is treated differently */
	A.elements[0][0] = 1.0; 
	Z.elements[0] = 0.0;
	for(i=1; i<nN + nV; i++) 
		A.elements[0][i] = A.elements[i][0] = 0.0;

	// A.printMatrix();
	// Z.printVector();


	/* Analyse and display results */
	X = solveLinearSystem(A, Z);
	std::cout << "----------------------------" << std::endl;
	std::cout << " Voltage sources: " << nV << std::endl; 
	std::cout << " Current sources: " << nI << std::endl;
	std::cout << "       Resistors: " << nR << std::endl; 
	std::cout << "           Nodes: " << nN << std::endl;
	std::cout << "----------------------------" << std::endl;
	for(i=0; i<nN; i++)
		// printf(" Node %3u = %10.6lf V\n", i, X.elements[i]);
		std::cout << "Node " << i << " = " << X.elements[i] << " V" << std::endl;
	std::cout << "----------------------------" << std::endl;
	if (nV) {
		for(i=0, cV=0; i<nC; i++)
			if (comp[i].type == voltage)
				// printf(" I(%s)    = %10.6lf A\n", e, );
				std::cout << "I( " << comp[i].name << ") = " << X.elements[nN + cV++] << " A" << std::endl;
		std::cout << "----------------------------" << std::endl;
	}
	
}

// Vector solveLinearSystem(Matrix A, Vector b) {
// 	/* Note: This function overwrites the contents of A and b. */
// 	unsigned int i, j, k;
// 	double mult, sum;
// 	Vector x(A.cols);

// 	/* reduce to upper triangular form */
// 	for (i=0; i<A.rows-1; i++)
// 		for (j=i+1; j<A.rows; j++) {   
// 			mult = -A.elements[j][i]/A.elements[i][i];
// 			for (k=i; k<A.cols; k++)
// 				A.elements[j][k] += mult*A.elements[i][k];
// 			b.elements[j] += mult*b.elements[i];
// 		}
// 	/* back substitute to find Vector x */
// 	for (i=A.rows-1; i>=0; i--) {
// 		for (j=i+1, sum = 0.0; j<A.cols; j++)
// 			sum += A.elements[i][j] * x.elements[j];
// 		x.elements[i] = (b.elements[i] - sum)/A.elements[i][i];
// 	}
// 	return x;
// }
