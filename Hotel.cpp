#include "Hotel.h"
#include <iostream>

using namespace std;

int Booking::counter = 0;

Hotel::Hotel(const string& name)
{
    hotelName = name;
    clientCounter = 0;
    employeeCounter = 0;
}

bool Hotel::RoomExists(int roomNumber) const
{
    return roomIndex.find(roomNumber) != roomIndex.end();
}

bool Hotel::ClientExists(int clientId) const
{
    return clientIndex.find(clientId) != clientIndex.end();
}

double Hotel::GetRoomPrice(int roomNumber) const
{
    int idx = roomIndex.at(roomNumber);
    return rooms[idx].GetPrice();
}

bool Hotel::IsRoomFreeForDates(int roomNumber, const Date& in, const Date& out) const
{
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetRoomNumber() != roomNumber) continue;

        if (RangesOverlap(in, out, it->GetCheckIn(), it->GetCheckOut()))
            return false;
    }
    return true;
}

void Hotel::AddRoom(int number, const string& type, double pricePerDay)
{
    if (RoomExists(number))
    {
        cout << "Room already exists.\n";
        return;
    }

    rooms.push_back(Room(number, type, pricePerDay));
    roomIndex[number] = (int)rooms.size() - 1;

    cout << "Room added.\n";
}

bool Hotel::RemoveRoom(int number)
{
    if (!RoomExists(number))
    {
        cout << "Room not found.\n";
        return false;
    }

    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetRoomNumber() == number)
        {
            cout << "Can't remove room: there are bookings for it.\n";
            return false;
        }
    }

    int idx = roomIndex[number];

    rooms.erase(rooms.begin() + idx);
    roomIndex.erase(number);

    roomIndex.clear();
    for (int i = 0; i < (int)rooms.size(); i++)
        roomIndex[rooms[i].GetNumber()] = i;

    cout << "Room removed.\n";
    return true;
}

void Hotel::ShowAllRooms() const
{
    if (rooms.empty())
    {
        cout << "No rooms.\n";
        return;
    }

    cout << "Rooms:\n";
    for (const auto& r : rooms)
    {
        cout << "  #" << r.GetNumber()
            << " | type: " << r.GetType()
            << " | price/day: " << r.GetPrice()
            << "\n";
    }
}

void Hotel::ShowFreeRoomsForDates(const Date& in, const Date& out) const
{
    bool any = false;
    for (const auto& r : rooms)
    {
        if (IsRoomFreeForDates(r.GetNumber(), in, out))
        {
            if (!any)
                cout << "Free rooms for " << Date::ToString(in) << " -> " << Date::ToString(out) << ":\n";
            any = true;

            cout << "  #" << r.GetNumber()
                << " | type: " << r.GetType()
                << " | price/day: " << r.GetPrice() << "\n";
        }
    }

    if (!any) cout << "No free rooms for these dates.\n";
}

void Hotel::AddEmployee(const string& name, const string& position)
{
    int newId = ++employeeCounter;
    employees.push_back(Employee(newId, name, position));
    cout << "Employee added. ID: " << newId << "\n";
}

void Hotel::ShowEmployees() const
{
    if (employees.empty())
    {
        cout << "No employees.\n";
        return;
    }

    cout << "Employees:\n";
    for (const auto& e : employees)
    {
        cout << "  ID: " << e.GetId()
            << " | Name: " << e.GetName()
            << " | Position: " << e.GetPosition() << "\n";
    }
}

void Hotel::AddClient(const string& name, int age)
{
    int newId = ++clientCounter;
    clients.push_back(Client(newId, name, age));
    clientIndex[newId] = (int)clients.size() - 1;

    cout << "Client added. ID: " << newId << "\n";
}

bool Hotel::RemoveClient(int clientId)
{
    if (!ClientExists(clientId))
    {
        cout << "Client not found.\n";
        return false;
    }

    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetClientId() == clientId)
        {
            cout << "Can't remove client: client has bookings.\n";
            return false;
        }
    }

    int idx = clientIndex[clientId];
    clients.erase(clients.begin() + idx);
    clientIndex.erase(clientId);

    clientIndex.clear();
    for (int i = 0; i < (int)clients.size(); i++)
        clientIndex[clients[i].GetId()] = i;

    cout << "Client removed.\n";
    return true;
}

void Hotel::ShowClients() const
{
    if (clients.empty())
    {
        cout << "No clients.\n";
        return;
    }

    cout << "Clients:\n";
    for (const auto& c : clients)
    {
        cout << "  ID: " << c.GetId()
            << " | Name: " << c.GetName()
            << " | Age: " << c.GetAge() << "\n";
    }
}

bool Hotel::MakeBooking(int clientId, int roomNumber, const Date& in, const Date& out, int days)
{
    if (!ClientExists(clientId))
    {
        cout << "Client not found.\n";
        return false;
    }
    if (!RoomExists(roomNumber))
    {
        cout << "Room not found.\n";
        return false;
    }
    if (!(in < out))
    {
        cout << "Dates are wrong: check-in must be before check-out.\n";
        return false;
    }
    if (days <= 0)
    {
        cout << "Days must be > 0.\n";
        return false;
    }

    if (!IsRoomFreeForDates(roomNumber, in, out))
    {
        cout << "Room is not free for these dates.\n";
        return false;
    }

    double total = GetRoomPrice(roomNumber) * days;
    Booking b(clientId, roomNumber, in, out, days, total);
    bookings.insert(b);

    cout << "Booking created. BookingID: " << b.GetBookingId()
        << " | Total: " << total << "\n";
    return true;
}

bool Hotel::CancelBooking(int bookingId)
{
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetBookingId() == bookingId)
        {
            bookings.erase(it);
            cout << "Booking canceled.\n";
            return true;
        }
    }

    cout << "Booking not found.\n";
    return false;
}

void Hotel::ShowBookings() const
{
    if (bookings.empty())
    {
        cout << "No bookings.\n";
        return;
    }

    cout << "Bookings (sorted by room + date):\n";
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        cout << "  BookingID: " << it->GetBookingId()
            << " | ClientID: " << it->GetClientId()
            << " | Room: " << it->GetRoomNumber()
            << " | " << Date::ToString(it->GetCheckIn())
            << " -> " << Date::ToString(it->GetCheckOut())
            << " | Days: " << it->GetDays()
            << " | Total: " << it->GetTotalPrice()
            << "\n";
    }
}

void Hotel::ShowBookingsByClient(int clientId) const
{
    bool any = false;

    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetClientId() == clientId)
        {
            if (!any) cout << "Bookings for client " << clientId << ":\n";
            any = true;

            cout << "  BookingID: " << it->GetBookingId()
                << " | Room: " << it->GetRoomNumber()
                << " | " << Date::ToString(it->GetCheckIn())
                << " -> " << Date::ToString(it->GetCheckOut())
                << " | Total: " << it->GetTotalPrice() << "\n";
        }
    }

    if (!any) cout << "No bookings for this client.\n";
}

void Hotel::ShowBookingsByRoom(int roomNumber) const
{
    bool any = false;

    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->GetRoomNumber() == roomNumber)
        {
            if (!any) cout << "Bookings for room " << roomNumber << ":\n";
            any = true;

            cout << "  BookingID: " << it->GetBookingId()
                << " | ClientID: " << it->GetClientId()
                << " | " << Date::ToString(it->GetCheckIn())
                << " -> " << Date::ToString(it->GetCheckOut())
                << " | Total: " << it->GetTotalPrice() << "\n";
        }
    }

    if (!any) cout << "No bookings for this room.\n";
}

void Hotel::ShowBookingsInRange(const Date& from, const Date& to) const
{
    if (!(from < to))
    {
        cout << "Range is wrong.\n";
        return;
    }

    bool any = false;
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (RangesOverlap(from, to, it->GetCheckIn(), it->GetCheckOut()))
        {
            if (!any)
                cout << "Bookings in range " << Date::ToString(from) << " -> " << Date::ToString(to) << ":\n";
            any = true;

            cout << "  BookingID: " << it->GetBookingId()
                << " | Room: " << it->GetRoomNumber()
                << " | ClientID: " << it->GetClientId()
                << " | " << Date::ToString(it->GetCheckIn())
                << " -> " << Date::ToString(it->GetCheckOut())
                << "\n";
        }
    }

    if (!any) cout << "No bookings in this range.\n";
}

double Hotel::TotalIncomeActive() const
{
    double sum = 0;
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
        sum += it->GetTotalPrice();
    return sum;
}

