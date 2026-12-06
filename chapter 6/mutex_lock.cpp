#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (from PPT)
volatile int lock = 0; // 0 = available, 1 = locked
int shared_counter = 0;

// Exact acquire() algorithm from PPT
void acquire(volatile int *L)
{
    while (*L != 0)
        ; // Busy wait (spinlock)
    *L = 1;
}

// Exact release() algorithm from PPT
void release(volatile int *L)
{
    *L = 0;
}

DWORD WINAPI process(LPVOID param)
{
    int id = *(int*)param;

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        acquire(&lock);

        // --- Critical Section ---
        cout << "Process " << id << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << id << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << id << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        release(&lock);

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