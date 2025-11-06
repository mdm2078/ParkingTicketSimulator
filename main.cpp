/*
----------------------------------------------------------
Author: Marvin McCuller
Course: CSC 222 - Object-Oriented Programming
Project: Parking Ticket Simulator
Term: Fall 2025
----------------------------------------------------------
*/

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// ------------------------- ParkedCar -------------------------
class ParkedCar {
private:
string make;
string model;
string color;
string licenseNumber;
int minutesParked;

public:
ParkedCar(string mk, string mdl, string clr, string lic, int minutes)
: make(mk), model(mdl), color(clr), licenseNumber(lic), minutesParked(minutes) {}

int getMinutesParked() const { return minutesParked; }
string getMake() const { return make; }
string getModel() const { return model; }
string getColor() const { return color; }
string getLicenseNumber() const { return licenseNumber; }
};

// ------------------------- ParkingMeter -------------------------
class ParkingMeter {
private:
int purchasedMinutes;

public:
ParkingMeter(int minutes) : purchasedMinutes(minutes) {}
int getPurchasedMinutes() const { return purchasedMinutes; }
};

// ------------------------- ParkingTicket -------------------------
class ParkingTicket {
private:
string carMake, carModel, carColor, carLicense;
string officerName, officerBadge;
int minutesOver;
double fine;

public:
ParkingTicket(const ParkedCar& car, const string& officer, const string& badge, int over, double f)
: carMake(car.getMake()), carModel(car.getModel()), carColor(car.getColor()),
carLicense(car.getLicenseNumber()), officerName(officer),
officerBadge(badge), minutesOver(over), fine(f) {}

void display() const {
cout << "\n*** Parking Ticket ***" << endl;
cout << "Officer: " << officerName << " | Badge Number: " << officerBadge << endl;
cout << "Vehicle License Number: " << carLicense << endl;
cout << "Make: " << carMake << " | Model: " << carModel << " | Color: " << carColor << endl;
cout << "Minutes Over: " << minutesOver << endl;
cout << "Parking Fee: $" << fixed << setprecision(2) << fine << endl;
}
};

// ------------------------- PoliceOfficer -------------------------
class PoliceOfficer {
private:
string name;
string badgeNumber;

static double calculateFine(int minutesOver) {
if (minutesOver <= 0) return 0;
int hoursOver = ceil(minutesOver / 60.0);
return 25.0 + (hoursOver - 1) * 10.0;
}

public:
PoliceOfficer(string n, string badge) : name(n), badgeNumber(badge) {}

ParkingTicket* inspectCar(const ParkedCar& car, const ParkingMeter& meter) const {
int minutesOver = car.getMinutesParked() - meter.getPurchasedMinutes();
if (minutesOver > 0) {
double fine = calculateFine(minutesOver);
return new ParkingTicket(car, name, badgeNumber, minutesOver, fine);
}
return nullptr;
}
};

// ------------------------- Main Program -------------------------
int main() {
cout << "Parking Ticket Simulator by Marvin McCuller\n\n";

// Scenario 1: Car parked legally
{
cout << "Scenario 1: A Car Is Parked Legally\n";
ParkedCar car("Toyota", "Camry", "Red", "XYZ123", 30);
ParkingMeter meter(40);
PoliceOfficer officer("John Doe", "5678");

ParkingTicket* ticket = officer.inspectCar(car, meter);
if (ticket) ticket->display();
else cout << "No ticket issued — car is legally parked.\n";
delete ticket;
}

// Scenario 2: Car parked illegally (less than an hour over)
{
cout << "\nScenario 2: A Car Is Parked Illegally (Less Than an Hour Over)\n";
ParkedCar car("Honda", "Accord", "Blue", "ABC987", 70);
ParkingMeter meter(60);
PoliceOfficer officer("Jane Smith", "1234");

ParkingTicket* ticket = officer.inspectCar(car, meter);
if (ticket) ticket->display();
delete ticket;
}

// Scenario 3: Car parked illegally (multiple hours over)
{
cout << "\nScenario 3: A Car Is Parked Illegally (Multiple Hours Over)\n";
ParkedCar car("Ford", "Mustang", "Black", "LMN456", 190);
ParkingMeter meter(60);
PoliceOfficer officer("James Brown", "4321");

ParkingTicket* ticket = officer.inspectCar(car, meter);
if (ticket) ticket->display();
delete ticket;
}

// Scenario 4: Multiple cars in a parking lot
{
cout << "\nScenario 4: Multiple Cars in a Parking Lot\n";
PoliceOfficer officer("A. Rivera", "B123");

vector<ParkedCar> cars = {
{"Nissan", "Altima", "White", "AAA111", 25},
{"Tesla", "Model 3", "Gray", "BBB222", 75},
{"BMW", "M3", "Blue", "CCC333", 121},
{"Toyota", "RAV4", "Green", "DDD444", 240}
};

ParkingMeter meter(60);
for (auto& car : cars) {
ParkingTicket* ticket = officer.inspectCar(car, meter);
if (ticket) ticket->display();
else cout << "No ticket for " << car.getLicenseNumber() << " — time remaining.\n";
delete ticket;
}
}

cout << "\nSimulation complete.\n";
return 0;
}