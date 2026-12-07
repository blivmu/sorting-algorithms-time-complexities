// Implementation file for the "numbers" class

#include "numbers.h" // include header file (contains all the libraries here too)



// Default constructor
numbers::numbers()
{
    arraySize = 0;
}



// function to generate the random integers between 0-9999
void numbers::genNums(int numOfNums)
{

    // for the number of the times the user wishes to generate integers (30k - 200k),
        // add a randomly generated integer w/ a value between 0 and 9999 (using the
        // modulo operator w/ division by 10000, thus only giving a remainder between
        // 0 - 9999 no matter how large the generated number)

    for (int i = 0; i < numOfNums; i++)
    {
        numberArray.push_back(rand() % 10000);
    }

}



// function to calculate (and return) the runtime of a sorting algorithm on a set of data
double numbers::calculateRuntime(std::vector<int> numberSet, void (*function)(std::vector<int>&))
{
    // (using "auto" data type declarations for this as to not bombard the lines with
        // the long data type names from the chrono library)

    // get the time at the start, prior to the running of the given function
    auto startTime = std::chrono::steady_clock::now();

    // run the inputted function with the inputted data set (the int vector-array)
    function(numberSet);
    
    // get the time after the function finishes running
    auto endTime = std::chrono::steady_clock::now();

    // calculate the runtime of the function, which is the difference between the
        // times before and after the function's run
        // (measured in milliseconds, converted to a double value)
    auto runtime = std::chrono::duration<double, std::milli>(endTime - startTime);

    // return that runtime (.count() belongs to the chrono library as well as "runtime" is of
        // a data type that's a class from that library)
    return runtime.count();
}


// same thing but with two extra (index variables) parameters for the two quickSort functions
double numbers::calculateRuntime(std::vector<int> numberSet, void (*function)(std::vector<int>&, int, int))
{

    auto startTime = std::chrono::steady_clock::now();

    // (intended for quicksort) calls the function with the initial index range from 0 - end (size - 1)
    function(numberSet, 0, numberSet.size() - 1);

    auto endTime = std::chrono::steady_clock::now();
    auto runtime = std::chrono::duration<double, std::milli>(endTime - startTime);

    return runtime.count();
}



///////////////////////////   SORTING ALGORITHMS   ///////////////////////////


// selection-sort algorithm
void numbers::selectionSort(std::vector<int>& arr)
{

    // do NOT need to create a duplicate of the array (this function and all subsequent
        // sorting algorithm functions will only be called thru "calculateRuntime", which
        // already passes the generated array by-value, not by-reference.

    // looping thru for the # of values in the array minus 1:
    for (int i = 0; i < arr.size() - 1; i++) {

        // initialize the index-holder of the next smallest value in the unsorted part
            // of the array to the current val. of "i"
        int indexOfNextLeast = i;

        // (nested) loop through entire UNSORTED part of the array (starting from i + 1):
        for (int j = (i + 1); j < arr.size(); j++){
            // if the current val. is less than the previously-found lowest (in unsorted portion):
            if (arr[j] < arr[indexOfNextLeast]) {
                // then track the index of this current-newfound lowest
                indexOfNextLeast = j;
            }
        }

        // use std's "swap()" function to swap the new-lowest into the NOW-sorted part of the array
        std::swap(arr[i], arr[indexOfNextLeast]);
    }

}



// insertion-sort algorithm
void numbers::insertionSort(std::vector<int>& arr)
{

    // looping through every index in the array starting from the SECOND index (index [1]):
    for (int i = 1; i < arr.size(); i++) {

        // create a temp. variable, "currInt", to hold the value at the current index
        int currInt = arr[i];

        // look back at the previously-sorted portion of the array (to the left of index [i] )
        int j = i - 1;

        // while the current value is less than the curr. part within the previously-sorted part:
        while (j >= 0 && arr[j] > currInt)
        {

            // move the values of the previously-sorted part one to the right (until we hit the 
                // place where the curr. integer goes, in between: left <= curr. <= right)
            arr[j + 1] = arr[j];

            j--;    // and keep moving back (if not at that in-between where curr. val. belongs yet)

        }

        arr[j + 1] = currInt;   // when that place is found, squeeze the curr. int in there
    }

}



// radix-sort
void numbers::radixSort(std::vector<int>& arr)
{
    // this is a backwards radix sort implementation (least digits->greatest digits)

    // create an array of 10 queues (buckets) for each number in a digit (0 - 9) 
        // (e.g. digits[1] = 1's bucket)
    std::queue<int> digits[10];

    // here, it can be safely assumed the max # of digits is 4 (9999 = max possible value)


    // (outer loop) sort by each digit, for the 4 digits that are possible to generate
    for (int i = 0; i < 4; i++)
    {
        
        // loopRun = 10 to the power of the iteration (the current digits place being sorted)
            // (e.g. if currently checking hundreds place, loopRun = 100)
        int loopRun = 1;
        for (int j = 0; j < i; j++) {
            loopRun *= 10;
        }

        // looping thru each value in the array:
        for (int k = 0; k < arr.size(); k++) {

            // for the current value (arr[k]):
                // 1) remove everything to the left of the current digits place being checked
                //      (in parameters, multiply current digits by another 10 times first, then modulo)
                // 2) truncate everything to the right (less than) curr. digits place (divide by loopRun)
            int currDigit = (arr[k] % (10 * loopRun)) / loopRun;

            // then push the current value into its respective queue (the single-digit number we get from
                // above is the queue it goes into)
                // (e.g. if above gets "7", then its full number goes into queue[7])
            digits[currDigit].push(arr[k]);

        }

        // clear entire current vector-array
        arr.clear();

        // loop through the 10 queues, pushing each number in order from queue 0 to queue 9
        for (int x = 0; x < 10; x++) {
            
            while (digits[x].empty() == false) {
                arr.push_back(digits[x].front());
                digits[x].pop();
            }

        }

    }   // end of outer loop

}



// (normal) quickSort algorithm
void numbers::quickSort(std::vector<int>& arr, int start, int end)
{
    // this is a Lomuto-partition implementation of quick sort

    // if the size of the current partition/area to sort is greater than 1:
    if (start < end) {

        // the pivot is the last value of the current partition area
        int pivotVal = arr[end];

        // initialize index var. "i" to the start - 1
        int i = start - 1;

        // looping through each index in the current partition area:
        for (int j = start; j < end; j++)
        {
            // if the current val is less than the pivot value:
            if (arr[j] < pivotVal) {
                i++;                            // increment "i"
                std::swap(arr[i], arr[j]);      // swap the values at "i" and current val.
            }

        }

        // swap the previous pivot node (at [end]) to the new index where it belongs (i + 1)
        std::swap(arr[i + 1], arr[end]);

        // the index of the new, now-sorted pivot is (i + 1):

        // recurse this function with the remaining areas to the left and right of the pivot 
        numbers::quickSort(arr, start, i);
        numbers::quickSort(arr, i + 2, end);

    }

}



// modified quick sort (uses insertionSort once partition area size <= 100)
void numbers::modiQuickSort(std::vector<int>& arr, int start, int end)
{

    // calculate the current sortArea (1 more than end - start, e.g. indices 0 to 99 = 100 indices)
    int sortArea = (end - start) + 1;

    // if the current partition's area (sortArea) is 100 or less indices:
    if (sortArea <= 100) {

        // then use INSERTION SORT on that partition area:
        
        // looping through every index in the sortArea starting from the SECOND index (start + 1):
        for (int i = start + 1; i <= end; i++) {

            // create a temp. variable, "currInt", to hold the value at the current index
            int currInt = arr[i];

            // check with previously-sorted portion of the area (to the left of index [i])
            int j = i - 1;

            // while the unsorted value is less than the current val. within the previously-sorted part:
            while (j >= start && arr[j] > currInt)
            {

                // move the values of the previously-sorted part one to the right (until we hit the 
                    // place where the curr. integer goes, in between: left <= curr. <= right)
                arr[j + 1] = arr[j];

                j--;    // and move back an index in the currently-sorted part

            }

            arr[j + 1] = currInt;   // when that place is found, squeeze the curr. int in there
        }


        return;     // return early from function once insertion sort finishes (if sortArea <= 100)
    }

    // else, run quicksort as usual on this subarea:


    int pivotVal = arr[end];
    int i = start - 1;

    // looping through each index in the current partition area:
    for (int j = start; j < end; j++)
    {
        if (arr[j] < pivotVal) {
            i++;
            std::swap(arr[i], arr[j]);
        }

    }

    std::swap(arr[i + 1], arr[end]);

    // recurse this (MODIFIED quicksort) function with the partitioned subareas
    numbers::modiQuickSort(arr, start, i);
    numbers::modiQuickSort(arr, i + 2, end);

}



// heapify() function, helper function for the heapSort function below
void numbers::heapify(std::vector<int>& arr, int heapSize, int root)
{

    // "root" = index # of the root of the heap

    // loop infinitely (until break is hit)
    for (;;) {

        // create 3 INDEX variables for the left child, right child, and greatest curr. value
        int greatest = root;
        int leftChild = (2 * root) + 1;
        int rightChild = (2 * root) + 2;

        // check if the left child exists inside the active heap AND if it's greater
            // than the current largest, and if yes, then the new curr. greatest = LC
        if (leftChild < heapSize && arr[leftChild] > arr[greatest])
        {
            greatest = leftChild;
        }

        // same thing as prior but with the right child
        if (rightChild < heapSize && arr[rightChild] > arr[greatest])
        {
            greatest = rightChild;
        }

        // if the parent is already >= both children, then this subtree is a valid max-heap
        if (greatest == root)
        {
            break;      // so break out of infinite loop
        }

        // otherwise, swap the parent with its larger child and continue loop (moving down the tree)
        std::swap(arr[root], arr[greatest]);
        root = greatest;    // new root (for next iteration) is the greatest from this iteration
    }

}

//  heapSort algorithm
void numbers::heapSort(std::vector<int>& arr)
{

    // turn the unsorted array into a max-heap:
        // (every index past ((array size / 2) - 1) is a leaf node in a binary tree (one node = 
        // still a valid max-heap))
    for (int i = (arr.size() / 2) - 1; i >= 0; i--)
    {
        numbers::heapify(arr, arr.size(), i);
    }

    // now, the "arr" is a max-heap with its largest value at index [0]

    // then, repeatedly move the max element (at index 0) to the end of the unsorted region
    for (int i = arr.size() - 1; i > 0; i--)
    {
        std::swap(arr[0], arr[i]);

        // heapify the shrunk unsorted portion again (indices 0 through i - 1)
        numbers::heapify(arr, i, 0);
    }

}


//////////////////////////////////////////////////////////////////////////////



// testing function to make sure all sorting algorithms work properly
    // (returns false if one of them isn't, and true if it is)
bool numbers::testSortAlgos()
{

    // generate 1000 random ints
    numbers::genNums(1000);
    arraySize = 1000;

    // create a copy of the array w/ the 1000 ints
    std::vector<int> arrghhh = numberArray;    // im a pirate arrrghhhhh

    // run selection sort on arrghhh (arrghhh[] is affected outside of sort func.)
    numbers::selectionSort(arrghhh);

    // looping thru every value of the array starting at the second index (index [1]),
        // check if the the previous value is the less than the current value, and if
        // the loop ever hits two values where [i - 1] > [i], return false (not in order)
    int prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }
    // else, continue with function (don't return anything)

    // reset "arrghhh" back to the unordered, randomly generated array
    arrghhh = numberArray;

    
    // now do the same for the rest of the sort algorithms:

    numbers::insertionSort(arrghhh);
    prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }
    arrghhh = numberArray;

    numbers::radixSort(arrghhh);
    prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }
    arrghhh = numberArray;

    numbers::quickSort(arrghhh, 0, arraySize - 1);
    prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }
    arrghhh = numberArray;

    numbers::modiQuickSort(arrghhh, 0, arraySize - 1);
    prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }
    arrghhh = numberArray;

    numbers::heapSort(arrghhh);
    prevInt = arrghhh[0];
    for (int i = 1; i < arraySize; i++) {
        if (prevInt > arrghhh[i]) {
            return false;
        }
        prevInt = arrghhh[i];
    }

    // if the function has made it to this point, then none of the checks above returned
        // "false", thus all sorting algorithms are working


    // clear the vector member variable "numberArray" and return "true" 
    numberArray.clear();
    arraySize = 0;
    return true;
}