#pragma once
#include <string>

using namespace std;

class Person
{
protected:
    int id;
    string name;

public:
    Person() : id(0), name("") {}
    Person(int id, const string& name) : id(id), name(name) {}

    int GetId() const { return id; }
    string GetName() const { return name; }
};


