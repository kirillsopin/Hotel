#pragma once
#include "Person.h"

using namespace std;

class Client : public Person
{
private:
    int age;

public:
    Client() : Person(), age(0) {}
    Client(int id, const string& name, int age)
        : Person(id, name), age(age) {
    }

    int GetAge() const { return age; }
};

