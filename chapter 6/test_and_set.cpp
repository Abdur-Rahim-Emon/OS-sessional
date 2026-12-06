#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (volatile ensures threads always read the latest value from memory)
volatile bool lock = false;
int shared_counter = 0;

// Atomic test_and_set function (prevents context-switch deadlock)
bool test_and_set(volatile bool *target)
{
    return __sync_lock_test_and_set(target, true);
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        while (test_and_set(&lock))
            ; /* do nothing */

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        lock = false;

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
Book soloution code but sometimes does not properly run 

#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (from PPT)
bool lock = false;
int shared_counter = 0; // Example shared resource

// Exact test_and_set function syntax from PPT
bool test_and_set(bool *target)
{
    bool rv = *target;
    *target = true;
    return rv;
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        while (test_and_set(&lock))
            ; // do nothing 

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        lock = false;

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
*/