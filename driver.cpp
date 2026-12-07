/* 

(during testing, I found that any # of random ints past 200k takes minutes for the O(n^2) algorithms, even 
on a top-of-the-line Intel Ultra-7 processor, thus I've decided to limit the max to 200k)

*/

#include "numbers.h" // include header file (contains all the libraries here too)

int main()
{

    // -------- INITIALIZATIONS ---------

    // seed the generator using the user's computer's current time (only need to run once PRIOR to generations)
    srand(time(0));		

    // create an object "currNumbers" of the "numbers" class
    numbers currNumbers;

    // create a double-array which will store the combined runtimes of the runs with each index being a different 
        // sorting algo. (of the 6 ones tested with this program) (initialize all values to 0.0)
    double runtimes[6] = { 0.0 };



    // -------- INITIAL TESTING --------
    std::cout << "Checking sorting functions...\n\n";

    // (tests if all the sorting algorithm functions are working, and quits program if not)
    if (currNumbers.testSortAlgos() == false) {
        std::cout << "Error! At least one sorting algorithm's function is broken.\n\n";
        std::cout << "[Press enter to finish.]";
        std::cin.get();
        return -1;
    }
    else {
        std::cout << "All sorting algorithm functions are operating as expected!\n"
            << "     Continuing...\n\n\n";
    }



    // -------- ACTUAL (COOL) STUFF ---------

    int intsToGen = 0;
    std::cout << "Enter a number (BETWEEN 30000 - 200000) of random integers to be generated and sorted:\n";

    // gets in the # of integers the user wishes to generate for this current set:
            // (between 30 thousand - 200 thousand, checks if valid + in-range inputs also)
    if (!(std::cin >> intsToGen))
    {
        std::cin.clear();
        std::cout << "\nInvalid input! Please try again.\n\n";
        return -1;
    }
    else if (intsToGen < 30000)
    {
        std::cin.clear();
        std::cout << "\nPlease enter a number between 30,000 and 200,000!!\n\n";
        return -1;
    }
    else if (intsToGen > 200000) {
        std::cin.clear();
        std::cout << "\nToo large of a data set size! Are you trying to set your computer on fire?!\n"
            << "      (Trust me, this is for your own good and your computer's too...)\n\n";
        return -1;
    }

    // if input is valid AND in-range:
    else {

        std::cout << "\n\nFor a set of [" << intsToGen << "] randomly-generated integers:\n\n";


        // run 5 times (the generation of 5 random sets of integers and sorting them)

        for (int run = 1; run <= 5; run++) {

            std::cout << "[Run #" << run << "]\n\n";

            // generates the random ints (between 0-9999) into currNumber's "numberArray" var.
            currNumbers.genNums(intsToGen);
            currNumbers.arraySize = intsToGen;

            double thisRuntime = 0.0;

            // runs each sorting algorithm on the generated set and prints their runtime (in milliseconds) 
            // and also adds the calculated runtime to the sorting algorithm's total runtime (in runtimes[])

            std::cout << "       Selection Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::selectionSort);
            std::cout << thisRuntime << " ms\n";
            runtimes[0] += thisRuntime;

            std::cout << "       Insertion Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::insertionSort);
            std::cout << thisRuntime << " ms\n";
            runtimes[1] += thisRuntime;

            std::cout << "           Radix Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::radixSort);
            std::cout << thisRuntime << " ms\n";
            runtimes[2] += thisRuntime;

            std::cout << "           Quick Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::quickSort);
            std::cout << thisRuntime << " ms\n";
            runtimes[3] += thisRuntime;

            std::cout << "  (Modif.) Quick Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::modiQuickSort);
            std::cout << thisRuntime << " ms\n";
            runtimes[4] += thisRuntime;

            std::cout << "            Heap Sort:   ";
            thisRuntime = currNumbers.calculateRuntime(currNumbers.numberArray, numbers::heapSort);
            std::cout << thisRuntime << " ms\n\n\n";
            runtimes[5] += thisRuntime;



            // reset currNumbers' "numberArray" and "arraySize" members variables
            currNumbers.numberArray.clear();
            currNumbers.arraySize = 0;
        }

    }


    std::cout << "-----------------------------------------------\n";

    // once the 5 runs are finished, calculate the average runtimes of each sorting algorithm 

    std::cout << "Average runtimes:\n\n";

    std::cout << "       Selection Sort:   " << (runtimes[0] / 5) << " ms\n";
    std::cout << "       Insertion Sort:   " << (runtimes[1] / 5) << " ms\n";
    std::cout << "           Radix Sort:   " << (runtimes[2] / 5) << " ms\n";
    std::cout << "           Quick Sort:   " << (runtimes[3] / 5) << " ms\n";
    std::cout << "  (Modif.) Quick Sort:   " << (runtimes[4] / 5) << " ms\n";
    std::cout << "            Heap Sort:   " << (runtimes[5] / 5) << " ms\n\n\n";


    // give time for user to see final averages before program quits
    std::cout << "\nThanks for using my demo!\n\n";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear cin's previous buffers
    std::cout << "[Press enter to finish.]\n";
    std::cin.get();


    return 0;
}

