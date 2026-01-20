#pragma once
#include <string>

using namespace std;

class Room
{
private:
    int number;
    string type;
    double pricePerDay;

public:
    Room() : number(0), type(""), pricePerDay(0) {}
    Room(int number, const string& type, double pricePerDay)
        : number(number), type(type), pricePerDay(pricePerDay) {
    }

    int GetNumber() const { return number; }
    string GetType() const { return type; }
    double GetPrice() const { return pricePerDay; }
};

