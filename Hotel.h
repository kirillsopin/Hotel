#pragma once
#include <vector>
#include <map>
#include <set>
#include <string>
#include "Room.h"
#include "Employee.h"
#include "Client.h"
#include "Booking.h"

using namespace std;

class Hotel
{
private:
    string hotelName;

    vector<Room> rooms;
    vector<Employee> employees;
    vector<Client> clients;

    map<int, int> roomIndex; 
    map<int, int> clientIndex; 

    multiset<Booking, BookingCompare> bookings;

    int clientCounter;
    int employeeCounter;

public:
    Hotel(const string& name);

    
    void AddRoom(int number, const string& type, double pricePerDay);
    bool RemoveRoom(int number);
    void ShowAllRooms() const;
    void ShowFreeRoomsForDates(const Date& in, const Date& out) const;

    
    void AddEmployee(const string& name, const string& position);
    void ShowEmployees() const;

    
    void AddClient(const string& name, int age);
    bool RemoveClient(int clientId);
    void ShowClients() const;

    
    bool MakeBooking(int clientId, int roomNumber, const Date& in, const Date& out, int days);
    bool CancelBooking(int bookingId);

    void ShowBookings() const;
    void ShowBookingsByClient(int clientId) const;
    void ShowBookingsByRoom(int roomNumber) const;
    void ShowBookingsInRange(const Date& from, const Date& to) const;

    double TotalIncomeActive() const;

private:
    bool ClientExists(int clientId) const;
    bool RoomExists(int roomNumber) const;
    bool IsRoomFreeForDates(int roomNumber, const Date& in, const Date& out) const;
    double GetRoomPrice(int roomNumber) const;
};


