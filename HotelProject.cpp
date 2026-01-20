#include <iostream>
#include <string>
#include "Hotel.h"
#include "Date.h"

using namespace std;

static void PrintMenu()
{
    cout << "\n=== HOTEL MENU (harder) ===\n";
    cout << "1  - Add room\n";
    cout << "2  - Remove room\n";
    cout << "3  - Show rooms\n";
    cout << "4  - Show free rooms for dates\n";
    cout << "5  - Add employee\n";
    cout << "6  - Show employees\n";
    cout << "7  - Add client\n";
    cout << "8  - Remove client\n";
    cout << "9  - Show clients\n";
    cout << "10 - Make booking\n";
    cout << "11 - Cancel booking\n";
    cout << "12 - Show all bookings\n";
    cout << "13 - Show bookings by client\n";
    cout << "14 - Show bookings by room\n";
    cout << "15 - Show bookings in range\n";
    cout << "16 - Total income (active)\n";
    cout << "0  - Exit\n";
    cout << "Choose: ";
}

static bool ReadDate(const string& text, Date& out)
{
    string s;
    cout << text;
    cin >> s;

    if (!Date::TryParse(s, out))
    {
        cout << "Wrong date format. Use YYYY-MM-DD.\n";
        return false;
    }
    return true;
}

int main()
{
    Hotel hotel("My Hotel");
    hotel.AddRoom(101, "single", 800);
    hotel.AddRoom(102, "double", 1200);
    hotel.AddRoom(201, "lux", 2500);

    hotel.AddEmployee("Alex", "Manager");
    hotel.AddEmployee("Bob", "Cook");

    hotel.AddClient("John Smith", 22);

    int choice;
    while (true)
    {
        PrintMenu();
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input error.\n";
            continue;
        }

        if (choice == 0) break;

        if (choice == 1)
        {
            int number;
            string type;
            double price;

            cout << "Room number: ";
            cin >> number;
            cout << "Type: ";
            cin >> type;
            cout << "Price per day: ";
            cin >> price;

            hotel.AddRoom(number, type, price);
        }
        else if (choice == 2)
        {
            int number;
            cout << "Room number: ";
            cin >> number;
            hotel.RemoveRoom(number);
        }
        else if (choice == 3)
        {
            hotel.ShowAllRooms();
        }
        else if (choice == 4)
        {
            Date in, out;
            if (!ReadDate("Check-in (YYYY-MM-DD): ", in)) continue;
            if (!ReadDate("Check-out (YYYY-MM-DD): ", out)) continue;
            hotel.ShowFreeRoomsForDates(in, out);
        }
        else if (choice == 5)
        {
            cin.ignore(10000, '\n');
            string name, position;

            cout << "Employee name: ";
            getline(cin, name);
            cout << "Position: ";
            getline(cin, position);

            hotel.AddEmployee(name, position);
        }
        else if (choice == 6)
        {
            hotel.ShowEmployees();
        }
        else if (choice == 7)
        {
            cin.ignore(10000, '\n');
            string name;
            int age;

            cout << "Client name: ";
            getline(cin, name);
            cout << "Age: ";
            cin >> age;

            hotel.AddClient(name, age);
        }
        else if (choice == 8)
        {
            int id;
            cout << "Client ID: ";
            cin >> id;
            hotel.RemoveClient(id);
        }
        else if (choice == 9)
        {
            hotel.ShowClients();
        }
        else if (choice == 10)
        {
            int clientId, roomNumber, days;
            Date in, out;

            cout << "Client ID: ";
            cin >> clientId;
            cout << "Room number: ";
            cin >> roomNumber;

            if (!ReadDate("Check-in (YYYY-MM-DD): ", in)) continue;
            if (!ReadDate("Check-out (YYYY-MM-DD): ", out)) continue;

            cout << "Days: ";
            cin >> days;

            hotel.MakeBooking(clientId, roomNumber, in, out, days);
        }
        else if (choice == 11)
        {
            int bookingId;
            cout << "Booking ID: ";
            cin >> bookingId;
            hotel.CancelBooking(bookingId);
        }
        else if (choice == 12)
        {
            hotel.ShowBookings();
        }
        else if (choice == 13)
        {
            int clientId;
            cout << "Client ID: ";
            cin >> clientId;
            hotel.ShowBookingsByClient(clientId);
        }
        else if (choice == 14)
        {
            int roomNumber;
            cout << "Room number: ";
            cin >> roomNumber;
            hotel.ShowBookingsByRoom(roomNumber);
        }
        else if (choice == 15)
        {
            Date from, to;
            if (!ReadDate("From (YYYY-MM-DD): ", from)) continue;
            if (!ReadDate("To   (YYYY-MM-DD): ", to)) continue;
            hotel.ShowBookingsInRange(from, to);
        }
        else if (choice == 16)
        {
            cout << "Total income (active bookings): " << hotel.TotalIncomeActive() << "\n";
        }
        else
        {
            cout << "Unknown option.\n";
        }
    }

    cout << "Bye!\n";
    return 0;
}
