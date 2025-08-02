//a program to benchmark the performance of creation, access, resize, access after resize of 2d array in eigen

#include <iostream>
#include "./eigen-3.4.0/Eigen/Dense"
#include <chrono>
#include <ctime>
#include <ratio>
#include <fstream>
#include <windows.h>
#include <psapi.h>

using namespace std;
using namespace Eigen;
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

    //create csv file if it does not exist
    ofstream file;
    file.open("mdab.csv", ios_base::app);

    //write header to csv file if it is empty
    ifstream ifile("mdab.csv");
    if (ifile.peek() == EOF)
    {
        file << "Operation, Library, Size, Time" << endl;
    }
    file.close();
    ifile.close();
    

    size_t n;
    size_t m;

    //get size_t values of matrix size from program arguments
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

    //memory usage before creation of matrix


    //start timer
    high_resolution_clock::time_point t1 = high_resolution_clock::now();
    size_t vm1, phm1;
    GetMemoryUsage(vm1, phm1);



    //create matrix
    MatrixXd A(n, m);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            A(i, j) = i + j;
    }

    //stop timer
    high_resolution_clock::time_point t2 = high_resolution_clock::now();
    size_t vm2, phm2;
    GetMemoryUsage(vm2, phm2);

    //calculate time
    duration<double> time_span = duration_cast<duration<double>>(t2 - t1);

    //calculate memory usage
    size_t vm = vm2 - vm1;
    size_t phm = phm2 - phm1;

    cout << "Time for creation of matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    //save result to csv file
    file.open("mdab.csv", ios_base::app);
    file << "Creation time, eigen, " << n << ", " << time_span.count() << endl;
    file << "Creation Virtual memory usage, eigen, " << n << ", " << vm << endl;
    file << "Creation Physical memory usage, eigen, " << n << ", " << phm << endl;

    //start timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    //access matrix
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            A(i, j) = A(i, j) + 1;
    }

    //stop timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    //calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    //calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;

    cout << "Time for access of matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;

    //save result to csv file
    file << "Access time, eigen, " << n << ", " << time_span.count() << endl;
    file << "Access Virtual memory usage, eigen, " << n << ", " << vm << endl;
    file << "Access Physical memory usage, eigen, " << n << ", " << phm << endl;

    //start timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    //resize matrix
    A.resize(n*2, m*2);
    for (i = 0; i < n*2; i++)
    {
        for (j = 0; j < m*2; j++)
            A(i, j) = i + j;
    }

    //stop timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    //calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    //calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;

    cout << "Time for resize of matrix: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;
    //save result to csv file
    file << "Resize time, eigen, " << n << ", " << time_span.count() << endl;
    file << "Resize Virtual memory usage, eigen, " << n << ", " << vm << endl;
    file << "Resize Physical memory usage, eigen, " << n << ", " << phm << endl;

    //start timer
    t1 = high_resolution_clock::now();
    GetMemoryUsage(vm1, phm1);

    //access matrix after resize
    for (i = 0; i < n*2; i++)
    {
        for (j = 0; j < m*2; j++)
            A(i, j) = A(i, j) + 1;
    }

    //stop timer
    t2 = high_resolution_clock::now();
    GetMemoryUsage(vm2, phm2);

    //calculate time
    time_span = duration_cast<duration<double>>(t2 - t1);

    //calculate memory usage
    vm = vm2 - vm1;
    phm = phm2 - phm1;
    
    cout << "Time for access of matrix after resize: " << time_span.count() << " seconds." << endl;
    cout << "Virtual memory usage: " << vm << " bytes." << endl;
    cout << "Physical memory usage: " << phm << " bytes." << endl;
    //save result to csv file
    file << "Access after resize time, eigen, " << n << ", " << time_span.count() << endl;
    file << "Access after resize Virtual memory usage, eigen, " << n << ", " << vm << endl;
    file << "Access after resize Physical memory usage, eigen, " << n << ", " << phm << endl;
    
    return 0;

}

