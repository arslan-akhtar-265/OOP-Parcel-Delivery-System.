/*
 * Author: Arslan Akhtar
 * Class: BSIT-2A
 * Course: Object Oriented Programming (OOP)
 * Description: Final Project - Parcel Delivery System
 */

#include <iostream>
#include "DeliveryManager.h"

using namespace std;

int main() {
    DeliveryManager manager;
    int choice;

    cout << "========================================\n";
    cout << "       PARCEL DELIVERY SYSTEM           \n";
    cout << "========================================\n";

    do {
        cout << "\n  ==== MAIN MENU ====\n"
            << "  1. Register Customer\n"
            << "  2. Register Delivery Agent\n"
            << "  3. Create Shipment\n"
            << "  4. Track Shipment\n"
            << "  5. Mark Shipment as Delivered\n"
            << "  6. View All Shipments\n"
            << "  0. Exit & Save Data\n"
            << "  Choice: ";
        cin >> choice;
        cout << "\n";

        switch (choice) {
        case 1: manager.registerCustomer(); break;
        case 2: manager.registerAgent();    break;
        case 3: manager.createShipment();   break;
        case 4: manager.trackShipment();    break;
        case 5: manager.markDelivered();    break;
        case 6: manager.viewAllShipments(); break;
        case 0: cout << "  Saving data... Exiting system. Goodbye!\n"; break;
        default: cout << "  Invalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}