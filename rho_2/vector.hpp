/*
 *         File: vector.h
 *       Author: Steve Gunn
 *      License: MIT License
 *         Date: 27th October 2018
 *  Description: Data structures and interfaces for operations on vectors.
 */

#pragma once

#ifndef _VECTOR_H
#define _VECTOR_H
#include <vector>
#include <iostream>

/* Data structure */ 

class Vector {
	public:
		std::vector<double> elements;
		Vector(const unsigned int length);
		static Vector createVectorFromFile(const char *filename);
		void printVector();
};

#endif
