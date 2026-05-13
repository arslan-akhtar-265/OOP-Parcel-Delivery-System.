#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"
#include "Address.h"

// Inherits from Person (Single Inheritance)
class Customer : public Person {
private:
    int customerId;
    Address address;
    int totalParcels;

public:
    Customer() : totalParcels(0), customerId(0) {}
    Customer(int id, string n, string p, string e, Address addr)
        : Person(n, p, e), customerId(id), address(addr), totalParcels(0) {
    }

    int getCustomerId() const { return customerId; }
    Address getAddress() const { return address; }
    int getTotalParcels() const { return totalParcels; }

    void incrementParcels() { totalParcels++; }

    // Overriding the base class method
    void displayInfo() const override {
        cout << "  Customer ID  : " << customerId << "\n";
        Person::displayInfo();
        cout << "  Address      : " << address.getFullAddress() << "\n"
            << "  Parcels Sent : " << totalParcels << "\n";
    }

    static Customer inputCustomer(int id, const string& role) {
        string n, p, e;
        cout << "\n  -- " << role << " Details --\n";
        cout << "  Enter Name  : "; cin.ignore(); getline(cin, n);
        cout << "  Enter Phone : "; getline(cin, p);
        cout << "  Enter Email : "; getline(cin, e);
        Address addr = Address::inputAddress(role + " Address");
        return Customer(id, n, p, e, addr);
    }
};

#endif