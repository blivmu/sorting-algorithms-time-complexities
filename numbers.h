// Header file for the "numbers" class

#ifndef numbers_h
#define numbers_h

#include <iostream>
#include <cstdlib>		// Includes C++'s library for srand()
#include <ctime>		// Includes C++'s library for time()
#include <vector>		// for vector
#include <chrono>		// Includes the chrono library (for runtime measurements)
#include <queue>		// includes STL's queue library (for radix sort)
#include <utility>		// include utility library for std::swap(a, b)
#include <limits>		// include limits (for cosmetic purposes at end of main() function)


class numbers
{

public:

	std::vector<int> numberArray;	// the vector-array of all the generated ints
	int arraySize;			// size of the array


	// generate random numbers function:
	void genNums(int numOfNums);
		

	// "calculateRuntime" function: 
		// 1) takes an int-array (passed by value) AND a pointer to a function
			// function in parameter must also be one that takes an int-vector as its
			// own parameter (such as the sorting algo. function below)
		// 2) returns the time that function took to finish when given that int-vector data set
	double calculateRuntime(std::vector<int>, void (*function)(std::vector<int> &));

	// same thing but overloaded to take a function with two extra parameters (two int vars.) (for the QuickSorts)
	double calculateRuntime(std::vector<int>, void (*function)(std::vector<int> &, int, int));


	// all the sorting functions (made static to allow for call-by-pointer of (*function) in main() function)
		// (are all pass-by-ref. as to not create excess overhead with copying the arrays for EVERY
		// single sort -- calculateRuntime() already passes the array by-value to create a copy of the arr
		// so the outermost array instance (in main()) remains unchanged and unsorted prior to each sorting)
	static void selectionSort	(std::vector<int> &);
	static void insertionSort	(std::vector<int> &);
	static void radixSort		(std::vector<int> &);
	static void quickSort		(std::vector<int> &, int, int);
	static void modiQuickSort	(std::vector<int> &, int, int);
	static void heapSort		(std::vector<int> &);


	// testing function to double-check if all sorting algorithms actually sort properly:
	bool testSortAlgos();

	
	numbers();		// default constructor


private:

	// helper function for the heapSort function
	static void heapify(std::vector<int>&, int, int);

};



#endif

