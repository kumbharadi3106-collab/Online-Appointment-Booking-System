#include <iostream>
#include <string>
using namespace std;

const int TOTAL_SLOTS = 6;

string slots[TOTAL_SLOTS] = {"9:00 AM", "10:00 AM", "11:00 AM", "1:00 PM", "2:00 PM", "3:00 PM"};
bool isBooked[TOTAL_SLOTS] = {false};
string bookedBy[TOTAL_SLOTS] = {""};

void viewSlots() {
    cout << "\n--- Available Slots ---\n";
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        cout << i + 1 << ". " << slots[i];
        if (isBooked[i])
            cout << " [Booked by: " << bookedBy[i] << "]";
        else
            cout << " [Available]";
        cout << "\n";
    }
}

void bookAppointment() {
    string name;
    int choice;
    cout << "\nEnter your name: ";
    cin >> name;
    viewSlots();
    cout << "Choose a slot number: ";
    cin >> choice;
    if (choice < 1 || choice > TOTAL_SLOTS) {
        cout << "Invalid slot.\n";
        return;
    }
    if (isBooked[choice - 1]) {
        cout << "Slot already booked. Try another.\n";
        return;
    }
    isBooked[choice - 1] = true;
    bookedBy[choice - 1] = name;
    cout << "Appointment Confirmed at " << slots[choice - 1] << " for " << name << "\n";
}

void rescheduleAppointment() {
    string name;
    int oldSlot, newSlot;
    cout << "\nEnter your name: ";
    cin >> name;
    viewSlots();
    cout << "Enter your current slot number: ";
    cin >> oldSlot;
    if (oldSlot < 1 || oldSlot > TOTAL_SLOTS || !isBooked[oldSlot - 1] || bookedBy[oldSlot - 1] != name) {
        cout << "No booking found for that name at that slot.\n";
        return;
    }
    cout << "Enter new slot number: ";
    cin >> newSlot;
    if (newSlot < 1 || newSlot > TOTAL_SLOTS) {
        cout << "Invalid slot.\n";
        return;
    }
    if (isBooked[newSlot - 1]) {
        cout << "New slot is already booked.\n";
        return;
    }
    isBooked[oldSlot - 1] = false;
    bookedBy[oldSlot - 1] = "";
    isBooked[newSlot - 1] = true;
    bookedBy[newSlot - 1] = name;
    cout << "Rescheduled to " << slots[newSlot - 1] << " for " << name << "\n";-
}

void cancelAppointment() {
    string name;
    int choice;
    cout << "\nEnter your name: ";
    cin >> name;
    viewSlots();
    cout << "Enter slot number to cancel: ";
    cin >> choice;
    if (choice < 1 || choice > TOTAL_SLOTS || !isBooked[choice - 1] || bookedBy[choice - 1] != name) {
        cout << "No booking found for that name at that slot.\n";
        return;
    }
    isBooked[choice - 1] = false;
    bookedBy[choice - 1] = "";
    cout << "Appointment at " << slots[choice - 1] << " cancelled for " << name << "\n";
}

int main() {
    int option;
    do {
        cout << "\n=== Online Appointment Booking System ===\n";
        cout << "1. Book Appointment\n";
        cout << "2. Reschedule Appointment\n";
        cout << "3. Cancel Appointment\n";
        cout << "4. View Slots\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> option;

        switch (option) {
            case 1: bookAppointment(); break;
            case 2: rescheduleAppointment(); break;
            case 3: cancelAppointment(); break;
            case 4: viewSlots(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (option != 5);

    return 0;
}