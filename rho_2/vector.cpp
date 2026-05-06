/*
 *         File: vector.c
 *       Author: Steve Gunn
 *      License: MIT License
 *         Date: 27th October 2018
 *  Description: Implementation to dynamically allocate and perform operations on vectors.
 */

#include <stdio.h>
#include <stdlib.h>
#include "vector.hpp"
#include <iostream>
#include <vector>

Vector::Vector(const unsigned int length = 0): elements(length) {}

Vector Vector::createVectorFromFile(const char *filename) {
	
	// Vector constructor 
	Vector v(0);
	double d;
	// unsigned int i;
	FILE *fPtr;
	
	/* Try to open the file */
	fPtr = fopen(filename, "r");
	if (!fPtr) { fprintf(stderr, "Could not open file: %s\n", filename); exit(EXIT_FAILURE); }
	
	/* Read the vector to find out the number of elements and dynamically allocate the memory */
	while(fscanf(fPtr, "%lf", &d) != EOF) {
		v.elements.push_back(d);
	}
		
	/* Do another pass to read in the elements */
	// rewind(fPtr);
	// for (i=0; i<v.length; i++)
	//	fscanf(fPtr, "%lf", &v.element[i]);

	fclose(fPtr);
	
	return v;
}

void Vector::printVector()
{
	unsigned int i;
	for (i=0; i<elements.size(); i++)
		// printf("[%d] = %lf\n", i, vec.element[i]);
		std::cout << "[" << i << "] = " << elements[i] << std::endl;
}
