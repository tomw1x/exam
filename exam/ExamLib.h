#pragma once
#ifndef EXAMLIB_H
#define EXAMLIB_H

#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>

#define MAX_ROOMS 50
#define MAX_GUESTS 100
#define NAME_LEN 50
#define PHONE_LEN 20
#define DATE_LEN 15

struct Room {
    int number;
    char type[NAME_LEN];
    int beds;
    double price;
    bool isOccupied;
};

struct Guest {
    char lastName[NAME_LEN];
    char firstName[NAME_LEN];
    char middleName[NAME_LEN];
    char phone[PHONE_LEN];
    int roomNumber;
    char checkInDate[DATE_LEN];
    char checkOutDate[DATE_LEN];
};

struct Hotel {
    Room rooms[MAX_ROOMS];
    Guest guests[MAX_GUESTS];
    int roomCount;
    int guestCount;
};

void initHotel(Hotel* hotel) {
    hotel->roomCount = 0;
    hotel->guestCount = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].isOccupied = false;
    }
}

void addRoom(Hotel* hotel) {
    if (hotel->roomCount >= MAX_ROOMS) {
        std::cout << "Error: Maximum rooms reached!\n";
        return;
    }

    Room newRoom;
    newRoom.isOccupied = false;

    std::cout << "Enter room number: ";
    std::cin >> newRoom.number;

    std::cout << "Enter room type: ";
    std::cin >> newRoom.type;

    std::cout << "Enter number of beds: ";
    std::cin >> newRoom.beds;

    std::cout << "Enter price per day: ";
    std::cin >> newRoom.price;

    hotel->rooms[hotel->roomCount] = newRoom;
    hotel->roomCount++;

    std::cout << "Room added successfully!\n";
}

void registerGuest(Hotel* hotel) {
    if (hotel->guestCount >= MAX_GUESTS) {
        std::cout << "Error: Maximum guests reached!\n";
        return;
    }

    Guest newGuest;
    int roomNum;
    bool roomFound = false;

    std::cout << "Enter room number to book: ";
    std::cin >> roomNum;

    for (int i = 0; i < hotel->roomCount; i++) {
        if (hotel->rooms[i].number == roomNum && !hotel->rooms[i].isOccupied) {
            roomFound = true;
            hotel->rooms[i].isOccupied = true;
            newGuest.roomNumber = roomNum;
            break;
        }
    }

    if (!roomFound) {
        std::cout << "Room not available or doesn't exist!\n";
        return;
    }

    std::cout << "Enter guest last name: ";
    std::cin >> newGuest.lastName;

    std::cout << "Enter guest first name: ";
    std::cin >> newGuest.firstName;

    std::cout << "Enter guest middle name: ";
    std::cin >> newGuest.middleName;

    std::cout << "Enter phone number: ";
    std::cin >> newGuest.phone;

    std::cout << "Enter check-in date (YYYY.MM.DD): ";
    std::cin >> newGuest.checkInDate;

    std::cout << "Enter check-out date (YYYY.MM.DD): ";
    std::cin >> newGuest.checkOutDate;

    hotel->guests[hotel->guestCount] = newGuest;
    hotel->guestCount++;

    std::cout << "Guest registered successfully!\n";
}

void showOccupiedRooms(Hotel* hotel) {
    std::cout << "\n=== OCCUPIED ROOMS ===\n";
    bool found = false;

    for (int i = 0; i < hotel->roomCount; i++) {
        if (hotel->rooms[i].isOccupied) {
            std::cout << "Room " << hotel->rooms[i].number
                << " | Type: " << hotel->rooms[i].type
                << " | Beds: " << hotel->rooms[i].beds
                << " | Price: " << hotel->rooms[i].price << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No occupied rooms.\n";
    }
}

void findGuest(Hotel* hotel) {
    char searchName[NAME_LEN];
    std::cout << "Enter last name to search: ";
    std::cin >> searchName;

    std::cout << "\n=== SEARCH RESULTS ===\n";
    bool found = false;

    for (int i = 0; i < hotel->guestCount; i++) {

        if (strcmp(hotel->guests[i].lastName, searchName) == 0) {
            std::cout << "Guest: " << hotel->guests[i].lastName << " "
                << hotel->guests[i].firstName << " "
                << hotel->guests[i].middleName << "\n";
            std::cout << "Phone: " << hotel->guests[i].phone << "\n";
            std::cout << "Room: " << hotel->guests[i].roomNumber << "\n";
            std::cout << "Check-in: " << hotel->guests[i].checkInDate << "\n";
            std::cout << "Check-out: " << hotel->guests[i].checkOutDate << "\n\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Guest not found.\n";
    }
}

void generateReport(Hotel* hotel) {
    char startDate[DATE_LEN], endDate[DATE_LEN];
    std::cout << "Enter start date (YYYY.MM.DD): ";
    std::cin >> startDate;
    std::cout << "Enter end date (YYYY.MM.DD): ";
    std::cin >> endDate;

    std::cout << "\n=== GUEST REPORT (" << startDate << " - " << endDate << ") ===\n";
    bool found = false;
    double totalIncome = 0.0;

    for (int i = 0; i < hotel->guestCount; i++) {
        if (strcmp(hotel->guests[i].checkInDate, startDate) >= 0 &&
            strcmp(hotel->guests[i].checkOutDate, endDate) <= 0) {

            std::cout << hotel->guests[i].lastName << " "
                << hotel->guests[i].firstName << " "
                << hotel->guests[i].middleName
                << " | Room: " << hotel->guests[i].roomNumber
                << " | Check-in: " << hotel->guests[i].checkInDate
                << " | Check-out: " << hotel->guests[i].checkOutDate << "\n";
            found = true;

            for (int j = 0; j < hotel->roomCount; j++) {
                if (hotel->rooms[j].number == hotel->guests[i].roomNumber) {
                    totalIncome += hotel->rooms[j].price;
                    break;
                }
            }
        }
    }

    if (!found) {
        std::cout << "No guests found in this period.\n";
    }
    else {
        std::cout << "\nTotal income: $" << std::fixed << std::setprecision(2) << totalIncome << "\n";
    }
}

void showMenu() {
    std::cout << "\n=== HOTEL MANAGEMENT SYSTEM ===\n";
    std::cout << "1. Add Room\n";
    std::cout << "2. Register Guest\n";
    std::cout << "3. Show Occupied Rooms\n";
    std::cout << "4. Find Guest\n";
    std::cout << "5. Generate Report\n";
    std::cout << "6. Exit\n";
    std::cout << "Choose option: ";
}

#endif