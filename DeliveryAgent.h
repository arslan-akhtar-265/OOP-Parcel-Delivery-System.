#ifndef DELIVERYAGENT_H
#define DELIVERYAGENT_H

#include "Person.h"

class DeliveryAgent : public Person {
private:
    int agentId;
    string vehicleType;
    bool available;
    int deliveriesCompleted;

public:
    DeliveryAgent() : agentId(0), available(true), deliveriesCompleted(0) {}
    DeliveryAgent(int id, string n, string p, string e, string vt)
        : Person(n, p, e), agentId(id), vehicleType(vt), available(true), deliveriesCompleted(0) {
    }

    int getAgentId() const { return agentId; }
    bool isAvailable() const { return available; }
    int getDeliveries() const { return deliveriesCompleted; }
    string getVehicle() const { return vehicleType; }

    void assignDelivery() { available = false; }
    void completeDelivery() { available = true; deliveriesCompleted++; }

    void displayInfo() const override {
        cout << "  Agent ID   : " << agentId << "\n";
        Person::displayInfo();
        cout << "  Vehicle    : " << vehicleType << "\n"
            << "  Available  : " << (available ? "Yes" : "No") << "\n"
            << "  Delivered  : " << deliveriesCompleted << " parcels\n";
    }

    static DeliveryAgent inputAgent(int id) {
        string n, p, e, v;
        cout << "\n  -- New Delivery Agent --\n";
        cout << "  Enter Name        : "; cin.ignore(); getline(cin, n);
        cout << "  Enter Phone       : "; getline(cin, p);
        cout << "  Enter Email       : "; getline(cin, e);
        cout << "  Enter Vehicle Type: "; getline(cin, v);
        return DeliveryAgent(id, n, p, e, v);
    }
};

#endif