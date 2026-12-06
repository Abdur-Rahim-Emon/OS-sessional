#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables
int available_copies = 1; // Only one copy of the textbook is left
volatile int lock = 0;    // Shared lock initialized to 0 (from PPT)

// Atomic compare_and_swap function
int compare_and_swap(volatile int *value, int expected, int new_value)
{
    return __sync_val_compare_and_swap(value, expected, new_value);
}

// Critical section function
void reserve_book(char server_name)
{
    if (available_copies > 0)
    {
        available_copies--;
        cout << "Server " << server_name
             << " successfully reserved the textbook! Remaining copies: "
             << available_copies << endl;
    }
    else
    {
        cout << "Server " << server_name
             << " failed to reserve. The textbook is already booked." << endl;
    }
}

DWORD WINAPI server_process(LPVOID param)
{
    char server_name = *(char*)param;

    // --- Entry Section (Exact PPT Algorithm) ---
    while (compare_and_swap(&lock, 0, 1) != 0)
        ; /* do nothing */

    // --- Critical Section ---
    reserve_book(server_name);

    // --- Exit Section (Exact PPT Algorithm) ---
    lock = 0;

    return 0;
}

int main()
{
    char serverA = 'A';
    char serverB = 'B';

    // Two servers trying to reserve the last copy simultaneously
    HANDLE tA = CreateThread(NULL, 0, server_process, &serverA, 0, NULL);
    HANDLE tB = CreateThread(NULL, 0, server_process, &serverB, 0, NULL);

    // Wait for both servers to finish
    WaitForSingleObject(tA, INFINITE);
    WaitForSingleObject(tB, INFINITE);

    // Close thread handles
    CloseHandle(tA);
    CloseHandle(tB);

    return 0;
}