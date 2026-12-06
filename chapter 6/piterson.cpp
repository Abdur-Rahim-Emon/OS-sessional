#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (from PPT)
bool flag[2] = {false, false};
int turn = 0;
int shared_counter = 0; // Example shared resource

// Process function (runs for Process 0 and Process 1)
DWORD WINAPI process(LPVOID param)
{
    int i = *(int*)param; // Current process ID (0 or 1)
    int j = 1 - i;        // Other process ID (1 or 0)

    for (int count = 0; count < 2; count++)
    {
        // --- Entry Section (Exact PPT Algorithm) ---
        flag[i] = true;
        turn = j;
        while (flag[j] && turn == j)
            ; // Busy wait (do nothing)

        // --- Critical Section ---
        cout << "Process " << i << " entered Critical Section." << endl;
        shared_counter++;
        cout << "Process " << i << " updated shared_counter to: " << shared_counter << endl;
        cout << "Process " << i << " leaving Critical Section." << endl;

        // --- Exit Section (Exact PPT Algorithm) ---
        flag[i] = false;

        // --- Remainder Section ---
        Sleep(100); // Small pause to simulate remainder work
    }

    return 0;
}

int main()
{
    int p0 = 0;
    int p1 = 1;

    // Create two threads for Process 0 and Process 1
    HANDLE t0 = CreateThread(NULL, 0, process, &p0, 0, NULL);
    HANDLE t1 = CreateThread(NULL, 0, process, &p1, 0, NULL);

    // Wait for both processes to finish
    WaitForSingleObject(t0, INFINITE);
    WaitForSingleObject(t1, INFINITE);

    // Close thread handles
    CloseHandle(t0);
    CloseHandle(t1);

    cout << "Final shared_counter value: " << shared_counter << endl;

    return 0;
}