#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Bus {
    int busID;
    string route;
    int totalSeats;
    vector<bool> seats; // true = reserved, false = available

    Bus(int id, string r, int seatsCount) {
        busID = id;
        route = r;
        totalSeats = seatsCount;
        seats.resize(seatsCount, false);
    }

    void displaySeats() {
        cout << "Bus " << busID << " (" << route << ") Seat Availability:\n";
        for (int i = 0; i < totalSeats; i++) {
            cout << "Seat " << i+1 << ": " 
                 << (seats[i] ? "Reserved" : "Available") << endl;
        }
    }

    bool reserveSeat(int seatNumber) {
        if (seatNumber < 1 || seatNumber > totalSeats) {
            cout << "Invalid seat number.\n";
            return false;
        }
        if (seats[seatNumber-1]) {
            cout << "Seat already reserved.\n";
            return false;
        }
        seats[seatNumber-1] = true;
        cout << "Seat " << seatNumber << " reserved successfully!\n";
        return true;
    }
};

int main() {
    vector<Bus> buses;
    buses.push_back(Bus(1, "Kuala Lumpur → Johor Bahru", 5));
    buses.push_back(Bus(2, "Penang → Kuala Lumpur", 5));

    int choice;
    do {
        cout << "\n=== Bus Reservation System ===\n";
        cout << "1. View Buses\n";
        cout << "2. Reserve Seat\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            for (auto &bus : buses) {
                cout << "Bus ID: " << bus.busID 
                     << " | Route: " << bus.route << endl;
                bus.displaySeats();
                cout << endl;
            }
        } else if (choice == 2) {
            int busID, seatNumber;
            cout << "Enter Bus ID: ";
            cin >> busID;
            cout << "Enter Seat Number: ";
            cin >> seatNumber;

            bool found = false;
            for (auto &bus : buses) {
                if (bus.busID == busID) {
                    bus.reserveSeat(seatNumber);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Bus not found.\n";
        } else if (choice == 3) {
            cout << "Exiting system. Goodbye!\n";
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

    return 0;
}
