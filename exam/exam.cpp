#include "ExamLib.h"
#include <iostream>

using namespace std;

int main() {
    Hotel hotel;
    initHotel(&hotel);

    int choice;

    do {
        showMenu();
        std::cin >> choice;

        switch (choice) {
        case 1:
            addRoom(&hotel);
            break;
        case 2:
            registerGuest(&hotel);
            break;
        case 3:
            showOccupiedRooms(&hotel);
            break;
        case 4:
            findGuest(&hotel);
            break;
        case 5:
            generateReport(&hotel);
            break;
        case 6:
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Invalid option!\n";
        }
    } while (choice != 6);

    return 0;
}