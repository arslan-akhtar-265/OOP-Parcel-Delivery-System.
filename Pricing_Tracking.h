#ifndef PRICING_TRACKING_H
#define PRICING_TRACKING_H

#include "Parcel.h"
#include <vector>

class Pricing {
private:
    double baseRate, fragileCharge, perishCharge, insuranceRate;

public:
    Pricing() : baseRate(150), fragileCharge(200), perishCharge(100), insuranceRate(0.02) {}

    double calculate(const Parcel& p) const {
        double cost = p.getWeight() * baseRate;
        if (p.getCategory() == "Fragile")    cost += fragileCharge;
        if (p.getCategory() == "Perishable") cost += perishCharge;
        cost += p.getDeclaredValue() * insuranceRate;
        return cost;
    }

    void displayRates() const {
        cout << "  Base Rate      : PKR " << baseRate << " /kg\n"
            << "  Fragile Charge : PKR " << fragileCharge << "\n"
            << "  Perishable Chg : PKR " << perishCharge << "\n"
            << "  Insurance Rate : " << insuranceRate * 100 << "%\n";
    }
};

class TrackingSystem {
private:
    struct Entry { string shipmentId, timestamp, location, description; };
    vector<Entry> log;

public:
    void addEntry(string sid, string ts, string loc, string desc) {
        log.push_back({ sid, ts, loc, desc });
    }

    void track(const string& sid) const {
        cout << "\n  ---- Tracking: " << sid << " ----\n";
        bool found = false;
        for (const auto& e : log) {
            if (e.shipmentId == sid) {
                cout << "  [" << e.timestamp << "] " << e.location << " -> " << e.description << "\n";
                found = true;
            }
        }
        if (!found) cout << "  No tracking records found.\n";
    }
};

#endif