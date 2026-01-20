#pragma once
#include "Date.h"

using namespace std;

class Booking
{
private:
    int bookingId;
    int clientId;
    int roomNumber;
    Date checkIn;
    Date checkOut;
    int days;
    double totalPrice;

    static int counter;

public:
    Booking()
        : bookingId(0), clientId(0), roomNumber(0),
        checkIn(), checkOut(), days(0), totalPrice(0) {
    }

    Booking(int clientId, int roomNumber, const Date& in, const Date& out, int days, double total)
        : clientId(clientId), roomNumber(roomNumber),
        checkIn(in), checkOut(out), days(days), totalPrice(total)
    {
        bookingId = ++counter;
    }

    int GetBookingId() const { return bookingId; }
    int GetClientId() const { return clientId; }
    int GetRoomNumber() const { return roomNumber; }
    Date GetCheckIn() const { return checkIn; }
    Date GetCheckOut() const { return checkOut; }
    int GetDays() const { return days; }
    double GetTotalPrice() const { return totalPrice; }
};

struct BookingCompare
{
    bool operator()(const Booking& a, const Booking& b) const
    {
        if (a.GetRoomNumber() != b.GetRoomNumber())
            return a.GetRoomNumber() < b.GetRoomNumber();

        if (a.GetCheckIn() < b.GetCheckIn()) return true;
        if (b.GetCheckIn() < a.GetCheckIn()) return false;

        // чтобы элементы не слипались в multiset
        return a.GetBookingId() < b.GetBookingId();
    }
};

