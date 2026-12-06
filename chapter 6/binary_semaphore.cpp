#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (from PPT)
volatile int mutex = 1; // Binary semaphore initialized to 1 (0 or 1)
int shared_counter = 0;

// Exact wait() operation from PPT
void wait(volatile int &S)
{
    while (S <= 0)
        ; // busy wait
    S--;
}

// Exact signal() operation from PPT
void signal(volatile int &S)
{
    S++;
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        wait(mutex);

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        signal(mutex);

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