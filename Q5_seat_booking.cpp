/*
 * Name       : Alishbah Urooj
 * Reg No     : L1S26BSCS0150
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

void loadSeats(int* row, int n);
void saveSeats(const int* row, int n);
bool allSame(const int* first, int count, int value);
void markSeats(int* first, int count, int value);
int countFree(const int* row, int n);

int main() {
    const int SIZE = 20;
    int row[SIZE];
    loadSeats(row, SIZE);

    int choice;
    do {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";
            for (int i = 0; i < SIZE; i++) {
                if (row[i] == 1)
                    cout << "X";
                else
                    cout << ".";
            }
            cout << endl;
        }
        else if (choice == 2 || choice == 3) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || start + count - 1 > SIZE) {
                cout << "Invalid seats!" << endl;
            }
            else if (choice == 2) {
                if (!allSame(row + start - 1, count, 0)) {
                    cout << "Seats not available!" << endl;
                }
                else {
                    markSeats(row + start - 1, count, 1);
                    saveSeats(row, SIZE);
                    cout << "Booked seats " << start << " to " << start + count - 1 << "." << endl;
                }
            }
            else {
                if (!allSame(row + start - 1, count, 1)) {
                    cout << "Those seats are not all booked!" << endl;
                }
                else {
                    markSeats(row + start - 1, count, 0);
                    saveSeats(row, SIZE);
                    cout << "Cancelled seats " << start << " to " << start + count - 1 << "." << endl;
                }
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, SIZE) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}

void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++)
        row[i] = 0;

    ifstream inFile("seats.txt");
    if (inFile) {
        for (int i = 0; i < n; i++) {
            if (!(inFile >> row[i])) {
                row[i] = 0;
            }
        }
    }
}

void saveSeats(const int* row, int n) {
    ofstream outFile("seats.txt");
    const int* p = row;
    for (int i = 0; i < n; i++, p++)
        outFile << *p << " ";
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value)
            return false;
    }
    return true;
}

void markSeats(int* first, int count, int value) {
    int* p = first;
    for (int i = 0; i < count; i++, p++)
        *p = value;
}

int countFree(const int* row, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0)
            count++;
    }
    return count;
}
