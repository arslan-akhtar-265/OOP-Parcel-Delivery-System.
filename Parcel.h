#ifndef PARCEL_H
#define PARCEL_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Parcel {
private:
    string parcelId, category;
    double weight, length, width, height, declaredValue;

public:
    Parcel() : weight(0), length(0), width(0), height(0), declaredValue(0) {}
    Parcel(string id, double w, double l, double wd, double h, string cat, double val)
        : parcelId(id), weight(w), length(l), width(wd), height(h), category(cat), declaredValue(val) {
    }

    string getParcelId() const { return parcelId; }
    double getWeight() const { return weight; }
    string getCategory() const { return category; }
    double getDeclaredValue() const { return declaredValue; }
    double getVolume() const { return length * width * height; }

    void display() const {
        cout << "  Parcel ID    : " << parcelId << "\n"
            << "  Category     : " << category << "\n"
            << "  Weight       : " << weight << " kg\n"
            << "  Dimensions   : " << length << "x" << width << "x" << height << " cm\n"
            << "  Volume       : " << getVolume() << " cm^3\n"
            << "  Declared Val : PKR " << fixed << setprecision(2) << declaredValue << "\n";
    }

    static Parcel inputParcel(const string& id) {
        double w, l, wd, h, val;
        int cat;
        string category;
        cout << "\n  -- Parcel Details --\n";
        cout << "  Enter Weight (kg)         : "; cin >> w;
        cout << "  Enter Length (cm)         : "; cin >> l;
        cout << "  Enter Width  (cm)         : "; cin >> wd;
        cout << "  Enter Height (cm)         : "; cin >> h;
        cout << "  Enter Declared Value (PKR): "; cin >> val;
        cout << "  Select Category:\n"
            << "    1. Standard\n    2. Fragile\n    3. Perishable\n  Choice: "; cin >> cat;

        if (cat == 2) category = "Fragile";
        else if (cat == 3) category = "Perishable";
        else category = "Standard";

        return Parcel(id, w, l, wd, h, category, val);
    }
};

#endif