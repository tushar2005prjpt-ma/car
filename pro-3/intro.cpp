#include <iostream>
using namespace std;

class Vehicle {
private:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    Vehicle() {
        vehicleID = 0;
        manufacturer = "";
        model = "";
        year = 0;
        totalVehicles++;
    }

    Vehicle(int id, string manu, string mod, int yr) {
        vehicleID = id;
        manufacturer = manu;
        model = mod;
        year = yr;
        totalVehicles++;
    }

    virtual ~Vehicle() {
        totalVehicles--;
    }

    void setVehicleID(int id) { vehicleID = id; }
    void setManufacturer(string m) { manufacturer = m; }
    void setModel(string m) { model = m; }
    void setYear(int y) { year = y; }

    int getVehicleID() { return vehicleID; }
    string getManufacturer() { return manufacturer; }
    string getModel() { return model; }
    int getYear() { return year; }

    virtual void display() {
        cout << "ID: " << vehicleID << " | " << manufacturer << " | " << model << " | " << year << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
private:
    string fuelType;
public:
    Car() : Vehicle() { fuelType = ""; }
    Car(int id, string manu, string mod, int yr, string fuel)
        : Vehicle(id, manu, mod, yr) { fuelType = fuel; }
    void display() { Vehicle::display(); cout << "Fuel: " << fuelType << endl; }
};

class ElectricCar : public Car {
private:
    int batteryCapacity;
public:
    ElectricCar(int id, string manu, string mod, int yr, string fuel, int b)
        : Car(id, manu, mod, yr, fuel) { batteryCapacity = b; }
    void display() { Car::display(); cout << "Battery: " << batteryCapacity << endl; }
};

class Aircraft {
protected:
    int flightRange;
public:
    Aircraft() { flightRange = 0; }
    Aircraft(int r) { flightRange = r; }
};

class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int id, string manu, string mod, int yr, string fuel, int r)
        : Car(id, manu, mod, yr, fuel), Aircraft(r) {}
    void display() {
        Car::display();
        cout << "Range: " << flightRange << endl;
    }
};

class SportsCar : public ElectricCar {
private:
    int topSpeed;
public:
    SportsCar(int id, string manu, string mod, int yr, string fuel, int b, int s)
        : ElectricCar(id, manu, mod, yr, fuel, b) { topSpeed = s; }
    void display() { ElectricCar::display(); cout << "Top Speed: " << topSpeed << endl; }
};

class Sedan : public Car {
public:
    Sedan(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}
};

class SUV : public Car {
public:
    SUV(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}
};

class VehicleRegistry {
private:
    Vehicle* list[100];
    int count;
public:
    VehicleRegistry() { count = 0; }

    void add(Vehicle* v) { list[count++] = v; }

    void show() {
        if (count == 0) { cout << "No vehicles\n"; return; }
        for (int i = 0; i < count; i++) list[i]->display();
    }

    void search(int id) {
        for (int i = 0; i < count; i++) {
            if (list[i]->getVehicleID() == id) {
                list[i]->display();
                return;
            }
        }
        cout << "Not found\n";
    }
};

int main() {
    VehicleRegistry r;
    int ch;

    while (1) {
        cout << "1.Add  2.View  3.Search  4.Exit : ";
        cin >> ch;
        if (ch == 4) break;

        if (ch == 1) {
            int type;
            cout << "1.Car 2.ElectricCar 3.FlyingCar 4.SportsCar 5.Sedan 6.SUV: ";
            cin >> type;

            int id, yr, b, s, range;
            string manu, mod, fuel;

            cout << "ID: "; cin >> id;
            cout << "Manufacturer: "; cin >> manu;
            cout << "Model: "; cin >> mod;
            cout << "Year: "; cin >> yr;

            if (type == 1) {
                cout << "Fuel: "; cin >> fuel;
                r.add(new Car(id, manu, mod, yr, fuel));
            }
            else if (type == 2) {
                cout << "Fuel: "; cin >> fuel;
                cout << "Battery: "; cin >> b;
                r.add(new ElectricCar(id, manu, mod, yr, fuel, b));
            }
            else if (type == 3) {
                cout << "Fuel: "; cin >> fuel;
                cout << "Range: "; cin >> range;
                r.add(new FlyingCar(id, manu, mod, yr, fuel, range));
            }
            else if (type == 4) {
                cout << "Fuel: "; cin >> fuel;
                cout << "Battery: "; cin >> b;
                cout << "Top Speed: "; cin >> s;
                r.add(new SportsCar(id, manu, mod, yr, fuel, b, s));
            }
            else if (type == 5) {
                cout << "Fuel: "; cin >> fuel;
                r.add(new Sedan(id, manu, mod, yr, fuel));
            }
            else if (type == 6) {
                cout << "Fuel: "; cin >> fuel;
                r.add(new SUV(id, manu, mod, yr, fuel));
            }
        }

        else if (ch == 2) r.show();
        else if (ch == 3) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            r.search(id);
        }
    }
    return 0;
}