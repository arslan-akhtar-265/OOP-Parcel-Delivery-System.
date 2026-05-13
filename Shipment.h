#ifndef SHIPMENT_H
#define SHIPMENT_H

#include "Customer.h"
#include "DeliveryAgent.h"
#include "Parcel.h"

class Shipment {
public:
    enum Status { PENDING, IN_TRANSIT, OUT_FOR_DELIVERY, DELIVERED, CANCELLED };

private:
    string shipmentId, dispatchDate, estimatedDelivery;
    Customer sender, receiver;
    Parcel parcel;
    DeliveryAgent agent;
    Address destination;
    double shippingCost;
    Status status;

public:
    Shipment() : shippingCost(0), status(PENDING) {}
    Shipment(string sid, Customer s, Customer r, Parcel p, DeliveryAgent a, Address dest, double cost, string dd, string ed)
        : shipmentId(sid), sender(s), receiver(r), parcel(p), agent(a), destination(dest), shippingCost(cost), status(IN_TRANSIT), dispatchDate(dd), estimatedDelivery(ed) {
    }

    string getShipmentId() const { return shipmentId; }
    Status getStatus() const { return status; }
    void updateStatus(Status s) { status = s; }

    string statusToString() const {
        switch (status) {
        case PENDING: return "Pending";
        case IN_TRANSIT: return "In Transit";
        case OUT_FOR_DELIVERY: return "Out for Delivery";
        case DELIVERED: return "Delivered";
        case CANCELLED: return "Cancelled";
        default: return "Unknown";
        }
    }

    void displayShipment() const {
        cout << "\n  == Shipment ID : " << shipmentId << " ==\n"
            << "  Status         : " << statusToString() << "\n"
            << "  Dispatch Date  : " << dispatchDate << "\n"
            << "  Est. Delivery  : " << estimatedDelivery << "\n"
            << "  Shipping Cost  : PKR " << fixed << setprecision(2) << shippingCost << "\n";
        cout << "\n  [Sender]\n";   sender.displayInfo();
        cout << "\n  [Receiver]\n"; receiver.displayInfo();
        cout << "\n  [Parcel]\n";   parcel.display();
        cout << "\n  [Agent]\n";    agent.displayInfo();
        cout << "  Destination    : " << destination.getFullAddress() << "\n";
    }
};

#endif