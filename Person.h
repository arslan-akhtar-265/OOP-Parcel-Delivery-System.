#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

using namespace std;

// Base class demonstrating abstraction and encapsulation
class Person {
protected:
    string name, phone, email;

public:
    Person() {}
    Person(string n, string p, string e) : name(n), phone(p), email(e) {}
    virtual ~Person() {} // Virtual destructor for proper cleanup

    string getName()  const { return name; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }

    // Virtual function demonstrating polymorphism
    virtual void displayInfo() const {
        cout << "  Name  : " << name << "\n"
            << "  Phone : " << phone << "\n"
            << "  Email : " << email << "\n";
    }
};

#endif