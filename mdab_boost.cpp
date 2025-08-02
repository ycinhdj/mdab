#include <iostream>
#include "boost_1_83_0/boost/multi_array.hpp"
#include <chrono>
#include <fstream>
#include <ctime>
#include <windows.h>
#include <psapi.h>

using namespace std;
using namespace std::chrono;

void GetMemoryUsage(size_t &virtualMemory, size_t &physicalMemory)
{
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&pmc, sizeof(pmc)))
    {
        virtualMemory = pmc.PrivateUsage;
        physicalMemory = pmc.WorkingSetSize;
    }
}

int main(int argc, char *argv[])
{
    // Create a CSV file if it does not exist
    ofstream file;
    file.open("mdab.csv", ios_base::app);

    // Write a header to the CSV file if it is empty
    ifstream ifile("mdab.csv");
    if (ifile.peek() == EOF)
    {
        file << "Operation, Library, Size, Time" << endl;
    }
    file.close();
    ifile.close();

    size_t n, m;

    // Get size_t values of the matrix size from program arguments
    if (argc == 3)
    {
        n = atoi(argv[1]);
        m = atoi(argv[2]);
    }
    else
    {
        cout << "Enter the size of the matrix: ";
        cin >> n >> m;
    }

    size_t i, j;

    // Memory usage before the creation of the matrix

    // Start the timer
    high_resolution_clock::time_point t1 = high_resolution_clock::now();
    size_t vm1, phm1;
    GetMemoryUsage(vm1, phm1);

    // Create a multi_array to represent the matrix
    boost::multi_array<double, 2> A(boost::extents[n][m]);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            A[i][j] = i + j;
    }

    // Stop the timer
    high_resolution_clock::time_point t2 = high_resolution_clock::now();
    size_t vm2, phm2;
    GetMemoryUsage(vm2, phm2);

    // Calculate time
    duration<double> time_span = duration_cast<duration<double>>(t2 - t1);

    // Calculate memory usage
    size_t vm = vm2 - vm1;
    size_t phm = phm2 - phm1;

    cout << "Time for the creation of the matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    // Save the result to the CSV file
    file.open("mdab.csv", ios_base::app);
    file << "Creation time, boost multiarray, " << n << ", " << time_span.count() << endl;
    file << "Creation Virtual memory usage, boost multiarray, " << n << ", " << vm << endl;
    file << "Creation Physical memory usage, boost multiarray, " << n << ", " << phm << endl;

    // Start the timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    // Access the matrix
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            A[i][j] = A[i][j] + 1;
    }

    // Stop the timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    // Calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    // Calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;

    cout << "Time for access of the matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    // Save the result to the CSV file
    file << "Access time, boost multiarray, " << n << ", " << time_span.count() << endl;
    file << "Access Virtual memory usage, boost multiarray, " << n << ", " << vm << endl;
    file << "Access Physical memory usage, boost multiarray, " << n << ", " << phm << endl;

    // Start the timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    // Resize the matrix
    A.resize(boost::extents[n * 2][m * 2]);
    for (i = 0; i < n * 2; i++)
    {
        for (j = 0; j < m * 2; j++)
            A[i][j] = i + j;
    }

    // Stop the timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    // Calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    // Calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;

    cout << "Time for resize of the matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    // Save the result to the CSV file
    file << "Resize time, boost multiarray, " << n << ", " << time_span.count() << endl;
    file << "Resize Virtual memory usage, boost multiarray, " << n << ", " << vm << endl;
    file << "Resize Physical memory usage, boost multiarray, " << n << ", " << phm << endl;

    // Start the timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    // Access the matrix after resize
    for (i = 0; i < n * 2; i++)
    {
        for (j = 0; j < m * 2; j++)
            A[i][j] = A[i][j] + 1;
    }

    // Stop the timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    // Calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    // Calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;

    cout << "Time for access of the matrix after resize: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    // Save the result to the CSV file
    file << "Access after resize time, boost multiarray, " << n << ", " << time_span.count() << endl;
    file << "Access after resize Virtual memory usage, boost multiarray, " << n << ", " << vm << endl;
    file << "Access after resize Physical memory usage, boost multiarray, " << n << ", " << phm << endl;

    return 0;
}
