/*
 *         File: matrix.c
 *       Author: Steve Gunn
 *      License: MIT License
 *         Date: 27th October 2018
 *  Description: Implementation to dynamically allocate and perform operations on matrices.
 */

#include <stdio.h>
#include <stdlib.h>
#include "matrix.hpp"
#include <vector>
#include <iostream>


// Default constuctor
Matrix::Matrix() {}

Matrix::Matrix(const unsigned int rows, const unsigned int cols): rows(rows), cols(cols) {
	elements.resize(rows, std::vector<double>(cols));
}

Matrix Matrix::createMatrixFromFile(const char *filename) {
	Matrix m;
	double d;
	unsigned int i, j, nE = 0;
	int c;
	FILE *fPtr;
	
	/* Try to open the file */
	fPtr = fopen(filename, "r");
	if (!fPtr) { fprintf(stderr, "Could not open file: %s\n", filename); exit(EXIT_FAILURE); }
	
	/* Read the matrix to find out the number of columns and rows */
	while(fscanf(fPtr, "%lf", &d) != EOF) {
		m.cols++;	
		while((c = fgetc(fPtr)) == ' ');
		if ((c == '\n') || (c == EOF)) 
			break;
		ungetc(c, fPtr);
	}		
	
	if (m.cols) {
		rewind(fPtr);
		while(fscanf(fPtr, "%lf", &d) != EOF) nE++;
		m.rows = nE / m.cols;
		m = Matrix(m.rows, m.cols);
	}
	
	// Do another pass to read in the elements 
	rewind(fPtr);
	for (i=0; i<m.rows; i++)
		for (j=0; j<m.cols; j++) 
			fscanf(fPtr, "%lf", &m.elements[i][j]);
	
	fclose(fPtr);
	return m; 
}
	
void Matrix::printMatrix() {
	unsigned int i, j;
	for (i=0; i<rows; i++)
		for (j=0; j<cols; j++)
			// printf("[%d][%d] = %f\n", i, j, mat.element[i][j]);
			std::cout << "[" << i << "][" << j << "] = " << elements[i][j] << std::endl;
}
