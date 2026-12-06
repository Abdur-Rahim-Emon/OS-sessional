#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (volatile ensures threads always read the latest value from memory)
volatile int lock = 0; // Shared integer lock initialized to 0 (from PPT)
int shared_counter = 0;

// Atomic compare_and_swap function (prevents context-switch deadlock)
int compare_and_swap(volatile int *value, int expected, int new_value)
{
    return __sync_val_compare_and_swap(value, expected, new_value);
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        while (compare_and_swap(&lock, 0, 1) != 0)
            ; /* do nothing */

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        lock = 0;

        // --- Remainder Section ---
        Sleep(100);
    }

    return 0;
}

int main()
{
    int p0 = 0;
    int p1 = 1;

    // Create two threads
    HANDLE t0 = CreateThread(NULL, 0, process, &p0, 0, NULL);
    HANDLE t1 = CreateThread(NULL, 0, process, &p1, 0, NULL);

    // Wait for both threads to finish
    WaitForSingleObject(t0, INFINITE);
    WaitForSingleObject(t1, INFINITE);

    // Close thread handles
    CloseHandle(t0);
    CloseHandle(t1);

    cout << "Final shared_counter value: " << shared_counter << endl;

    return 0;
}
/*
===========solving books approach whcih is not hardware based solution 
           software based solution but the approach follows the book solution 
         
#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (from PPT)
volatile int lock = 0; // Shared integer lock initialized to 0
int shared_counter = 0;

// Exact compare_and_swap function syntax from PPT
int compare_and_swap(volatile int *value, int expected, int new_value)
{
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        while (compare_and_swap(&lock, 0, 1) != 0)
            ; // do nothing 

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        lock = 0;

        // --- Remainder Section ---
        Sleep(100);
    }

    return 0;
}

int main()
{
    int p1 = 1;
    int p2 = 2;

    // Create two threads for Process 1 and Process 2
    HANDLE t1 = CreateThread(NULL, 0, process, &p1, 0, NULL);
    HANDLE t2 = CreateThread(NULL, 0, process, &p2, 0, NULL);

    // Wait for both processes to finish
    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    // Close thread handles
    CloseHandle(t1);
    CloseHandle(t2);

    cout << "Final shared_counter value: " << shared_counter << endl;

    return 0;
}
*/