/*
 * Name       : Alishbah Urooj
 * Reg No     : L1S26BSCS0150
 * Assignment : 03 - Pointers
 * Question   : Q1 - Score Sorter (Debugging)
 */

#include <iostream>
using namespace std;

void swapPtr(int* a, int* b);
void sortThree(int* a, int* b, int* c);
int sumThree(const int* a, const int* b, const int* c);

int main() {
    int x, y, z;
    cout << "Enter three scores: ";
    cin >> x >> y >> z;

    // FIX 1: sortThree needs the addresses of the three variables.
    sortThree(&x, &y, &z);
    cout << "Sorted: " << x << " " << y << " " << z << endl;

    // FIX 2: top must point to z before it is dereferenced.
    int* top = &z;
    cout << "Highest: " << *top << endl;

    cout << "Total: " << sumThree(&x, &y, &z) << endl;
    return 0;
}

void swapPtr(int* a, int* b) {
    // FIX 3: swap the values at the addresses, not the local pointer addresses.
    int t = *a;
    *a = *b;
    *b = t;
}

void sortThree(int* a, int* b, int* c) {
    // FIX 4: compare the values stored at the pointers, not their addresses.
    if (*a > *b) swapPtr(a, b);
    if (*b > *c) swapPtr(b, c);
    // FIX 5: pass a and b, not the addresses of the pointer parameters.
    if (*a > *b) swapPtr(a, b);
}

int sumThree(const int* a, const int* b, const int* c) {
    // FIX 6: const values cannot be changed; return their sum directly.
    return *a + *b + *c;
}
