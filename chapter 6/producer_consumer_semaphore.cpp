#include <iostream>
#include <windows.h>

using namespace std;

const int N = 6; // Buffer size from PPT
int buffer[N];
int in = 0;
int out = 0;
int next_item = 1;

// Semaphores and Mutex (from PPT)
HANDLE empty_sem; // Initialized to N (6)
HANDLE full_sem;  // Initialized to 0
HANDLE M;         // Mutex lock

// --- Helper functions matching PPT syntax ---
void wait(HANDLE &S)
{
    WaitForSingleObject(S, INFINITE);
}

void signal(HANDLE &S)
{
    ReleaseSemaphore(S, 1, NULL);
}

void lock(HANDLE &mutex)
{
    WaitForSingleObject(mutex, INFINITE);
}

void unlock(HANDLE &mutex)
{
    ReleaseMutex(mutex);
}

int prod_item()
{
    return next_item++;
}

void insert(int item)
{
    buffer[in] = item;
    cout << "Producer inserted item " << item << " at index " << in << endl;
    in = (in + 1) % N;
}

int remove()
{
    int item = buffer[out];
    cout << "Consumer removed  item " << item << " from index " << out << endl;
    out = (out + 1) % N;
    return item;
}

void cons_item(int item)
{
    // Simulate consuming the item
    Sleep(150);
}

// --- Producer Thread (Exact PPT Algorithm) ---
DWORD WINAPI producer(LPVOID param)
{
    for (int i = 0; i < 8; i++)
    {
        int item = prod_item();
        wait(empty_sem);
        lock(M);
        insert(item);
        unlock(M);
        signal(full_sem);

        Sleep(50);
    }
    return 0;
}

// --- Consumer Thread (Exact PPT Algorithm) ---
DWORD WINAPI consumer(LPVOID param)
{
    for (int i = 0; i < 8; i++)
    {
        wait(full_sem);
        lock(M);
        int item = remove();
        unlock(M);
        signal(empty_sem);
        cons_item(item);
    }
    return 0;
}

int main()
{
    // Initialize semaphores and mutex (from PPT: full = 0, empty = N)
    empty_sem = CreateSemaphore(NULL, N, N, NULL);
    full_sem  = CreateSemaphore(NULL, 0, N, NULL);
    M         = CreateMutex(NULL, FALSE, NULL);

    // Create Producer and Consumer threads
    HANDLE prod_thread = CreateThread(NULL, 0, producer, NULL, 0, NULL);
    HANDLE cons_thread = CreateThread(NULL, 0, consumer, NULL, 0, NULL);

    // Wait for both threads to finish
    WaitForSingleObject(prod_thread, INFINITE);
    WaitForSingleObject(cons_thread, INFINITE);

    // Clean up handles
    CloseHandle(prod_thread);
    CloseHandle(cons_thread);
    CloseHandle(empty_sem);
    CloseHandle(full_sem);
    CloseHandle(M);

    cout << "All items produced and consumed successfully!" << endl;

    return 0;
}
/*
========= solve of exact following the slide 
          but one majore problem . In actual coding same syntax cannot provide synchornization 
      #include <iostream>
#include <windows.h>

using namespace std;

// Shared variables (Exact names and values from PPT)
const int N = 6;
int buffer[N];
int in = 0;
int out = 0;
int next_item = 1;

volatile int full = 0;
volatile int empty_slots = N; // Represents 'empty' from PPT
volatile int M = 0;           // Mutex M (0 = unlocked, 1 = locked)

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

// Mutex lock() and unlock() from PPT
void lock(volatile int &mutex)
{
    while (mutex != 0)
        ; // busy wait
    mutex = 1;
}

void unlock(volatile int &mutex)
{
    mutex = 0;
}

int prod_item()
{
    return next_item++;
}

void insert(int item)
{
    buffer[in] = item;
    cout << "Produced item: " << item << endl;
    in = (in + 1) % N;
}

int remove_item()
{
    int item = buffer[out];
    cout << "Consumed item: " << item << endl;
    out = (out + 1) % N;
    return item;
}

void cons_item(int item)
{
    Sleep(150); // Simulate consuming the item
}

// --- Producer (Exact PPT Algorithm) ---
DWORD WINAPI Producer(LPVOID param)
{
    while (true)
    {
        int item = prod_item();
        wait(empty_slots);
        lock(M);
        insert(item);
        unlock(M);
        signal(full);

        Sleep(100);
    }
    return 0;
}

// --- Consumer (Exact PPT Algorithm) ---
DWORD WINAPI Consumer(LPVOID param)
{
    while (true)
    {
        wait(full);
        lock(M);
        int item = remove_item();
        unlock(M);
        signal(empty_slots);
        cons_item(item);
    }
    return 0;
}

int main()
{
    HANDLE t1 = CreateThread(NULL, 0, Producer, NULL, 0, NULL);
    HANDLE t2 = CreateThread(NULL, 0, Consumer, NULL, 0, NULL);

    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    CloseHandle(t1);
    CloseHandle(t2);

    return 0;
}    
*/