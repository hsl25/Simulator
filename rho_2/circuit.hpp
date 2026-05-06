/*
 *         File: circuit.h
 *       Author: Steve Gunn
 *      License: MIT License
 *         Date: 27th October 2018
 *  Description: Data structures and interfaces for modified nodal analysis of a circuit containing 
 *               voltage sources, current sources and resistors.
 */

#ifndef _CIRCUIT_H
#define _CIRCUIT_H

#include "vector.hpp"
#include "matrix.hpp"
#include <vector>

/* Data Structures */

typedef enum{
    resistor,
    voltage,
    current
} CompType;

struct Component {
    char name[21];
    double value;
    int n1;
    int n2;
    CompType type;
};

class Circuit {
	private:
		int nC = 0;
		int nN = 0;
		int nV = 0;
		int nR = 0; 
		int nI = 0;
		std::vector<Component> comp;
	public:
		Circuit();
		static Circuit createCircuitFromFile(const char *filename);
		void analyseCircuit();
};

Vector solveLinearSystem(Matrix A, Vector b);


#endif