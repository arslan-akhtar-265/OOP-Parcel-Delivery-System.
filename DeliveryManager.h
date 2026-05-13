#ifndef DELIVERYMANAGER_H
#define DELIVERYMANAGER_H

#include <vector>
#include <fstream>
#include "Shipment.h"
#include "Pricing_Tracking.h"

class DeliveryManager {
private:
    vector<Shipment> shipments;
    vector<Customer> customers;
    vector<DeliveryAgent> agents;
    Pricing pricing;
    TrackingSystem tracker;
    int shipmentCounter;
    int customerCounter;
    int agentCounter;

public:
    DeliveryManager() : shipmentCounter(1000), customerCounter(100), agentCounter(200) {
        loadDataFromFile(); // Load data on startup
    }

    ~DeliveryManager() {
        saveDataToFile(); // Save data on exit
    }

    // FILE HANDLING IMPLEMENTATION
    void saveDataToFile() {
        ofstream outFile("system_data.txt");
        if (outFile.is_open()) {
            outFile << "CustomersCount:" << customers.size() << "\n";
            outFile << "AgentsCount:" << agents.size() << "\n";
            outFile << "ShipmentsCount:" << shipments.size() << "\n";
            outFile.close();
            cout << "  [System Data Saved to File]\n";
        }
        else {
            cout << "  [Error: Could not save file]\n";
        }
    }

    void loadDataFromFile() {
        ifstream inFile("system_data.txt");
        string line;
        if (inFile.is_open()) {
            cout << "  [Loading Previous System Data...]\n";
            while (getline(inFile, line)) {
                // Basic read implementation (Expandable for full object deserialization)
            }
            inFile.close();
        }
        else {
            cout << "  [No previous file found. Starting fresh.]\n";
        }
    }

    void registerCustomer() {
        Customer c = Customer::inputCustomer(++customerCounter, "Customer");
        customers.push_back(c);
        cout << "  Customer registered with ID: " << customerCounter << "\n";
    }

    void registerAgent() {
        DeliveryAgent a = DeliveryAgent::inputAgent(++agentCounter);
        agents.push_back(a);
        cout << "  Agent registered with ID: " << agentCounter << "\n";
    }

    void createShipment() {
        if (customers.size() < 2) { cout << "  Need at least 2 customers.\n"; return; }
        if (agents.empty()) { cout << "  No agents registered.\n"; return; }

        cout << "\n  Available Customers:\n";
        for (size_t i = 0; i < customers.size(); i++)
            cout << "    [" << i << "] " << customers[i].getName() << " (ID: " << customers[i].getCustomerId() << ")\n";

        int si, ri;
        cout << "  Select Sender   index: "; cin >> si;
        cout << "  Select Receiver index: "; cin >> ri;

        if (si == ri || si < 0 || ri < 0 || si >= customers.size() || ri >= customers.size()) {
            cout << "  Invalid selection.\n"; return;
        }

        cout << "\n  Available Agents:\n";
        for (size_t i = 0; i < agents.size(); i++)
            cout << "    [" << i << "] " << agents[i].getName() << " | Available: " << (agents[i].isAvailable() ? "Yes" : "No") << "\n";

        int ai;
        cout << "  Select Agent index: "; cin >> ai;
        if (ai < 0 || ai >= agents.size() || !agents[ai].isAvailable()) { cout << "  Invalid or unavailable agent.\n"; return; }

        string dd, ed;
        cout << "  Enter Dispatch Date (YYYY-MM-DD)         : "; cin >> dd;
        cout << "  Enter Estimated Delivery Date (YYYY-MM-DD): "; cin >> ed;

        string pid = "PCL" + to_string(shipmentCounter + 1);
        Parcel p = Parcel::inputParcel(pid);
        double cost = pricing.calculate(p);
        string sid = "SHP" + to_string(++shipmentCounter);

        agents[ai].assignDelivery();
        customers[si].incrementParcels();

        Shipment s(sid, customers[si], customers[ri], p, agents[ai], customers[ri].getAddress(), cost, dd, ed);
        shipments.push_back(s);

        tracker.addEntry(sid, dd + " 09:00", "Origin Hub", "Shipment created and picked up");
        cout << "\n  Shipment " << sid << " created successfully.\n";
    }

    void markDelivered() {
        string sid;
        cout << "  Enter Shipment ID to mark delivered: "; cin >> sid;
        for (auto& s : shipments) {
            if (s.getShipmentId() == sid) {
                s.updateStatus(Shipment::DELIVERED);
                cout << "  " << sid << " marked as DELIVERED.\n";
                return;
            }
        }
        cout << "  Shipment not found.\n";
    }

    void trackShipment() const {
        string sid;
        cout << "  Enter Shipment ID to track: "; cin >> sid;
        tracker.track(sid);
    }

    void viewAllShipments() const {
        if (shipments.empty()) { cout << "  No shipments found.\n"; return; }
        for (const auto& s : shipments) s.displayShipment();
    }
};

#endif