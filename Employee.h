#pragma once
#include "Person.h"
#include <string>

using namespace std;

class Employee : public Person
{
private:
    string position;

public:
    Employee() : Person(), position("") {}
    Employee(int id, const string& name, const string& position)
        : Person(id, name), position(position) {
    }

    string GetPosition() const { return position; }
};


