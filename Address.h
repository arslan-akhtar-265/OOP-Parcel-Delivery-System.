#ifndef ADDRESS_H
#define ADDRESS_H

#include <iostream>
#include <string>

using namespace std;

// Encapsulates address details for customers and shipments
class Address {
private:
    string street, city, state, zipCode, country;

public:
    Address() {}
    Address(string st, string ct, string sv, string zp, string cn)
        : street(st), city(ct), state(sv), zipCode(zp), country(cn) {}

    string getFullAddress() const {
        return street + ", " + city + ", " + state + " - " + zipCode + ", " + country;
    }
    
    string getCity() const { return city; }

    static Address inputAddress(const string& label) {
        string st, ct, sv, zp, cn;
        cout << "  Enter " << label << " Street  : "; cin.ignore(); getline(cin, st);
        cout << "  Enter " << label << " City    : "; getline(cin, ct);
        cout << "  Enter " << label << " State   : "; getline(cin, sv);
        cout << "  Enter " << label << " Zip Code: "; getline(cin, zp);
        cout << "  Enter " << label << " Country : "; getline(cin, cn);
        return Address(st, ct, sv, zp, cn);
    }
};

#endif