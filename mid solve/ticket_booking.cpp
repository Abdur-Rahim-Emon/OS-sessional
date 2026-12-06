#include <iostream>
#include <windows.h>

using namespace std;

// Shared variables
int available_seats = 1;
int lock = 0; // Shared integer lock initialized to 0 (from PPT)

// Exact compare_and_swap function syntax from PPT
int compare_and_swap(int *value, int expected, int new_value)
{
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}

DWORD WINAPI book_seat(LPVOID param)
{
    int thread_id = *(int*)param;

    // Entry section (exact PPT algorithm)
    while (compare_and_swap(&lock, 0, 1) != 0)
        ; /* do nothing */

    /* --- Critical Section --- */
    if (available_seats > 0)
    {
        available_seats--;
        cout << "Thread " << thread_id
             << " successfully booked the last seat! Remaining seats: "
             << available_seats << endl;
    }
    else
    {
        cout << "Thread " << thread_id
             << " failed to book the seat. No seats available." << endl;
    }
    /* ------------------------ */

    // Exit section (exact PPT algorithm)
    lock = 0;

    return 0;
}

int main()
{
    int id1 = 1;
    int id2 = 2;

    HANDLE user1 = CreateThread(NULL, 0, book_seat, &id1, 0, NULL);
    HANDLE user2 = CreateThread(NULL, 0, book_seat, &id2, 0, NULL);

    WaitForSingleObject(user1, INFINITE);
    WaitForSingleObject(user2, INFINITE);

    CloseHandle(user1);
    CloseHandle(user2);

    return 0;
}