#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Vehicle {
protected:
    string name;
    string number;

public:
    Vehicle() {}

    Vehicle(string name, string number) : name(name), number(number) {}

    virtual void displayDetails() {
        cout << "Vehicle Name: " << name << endl;
        cout << "Vehicle Number: " << number << endl;
    }

    virtual void saveDetails(fstream& file) {
        file << name << "\n" << number << "\n";
    }

    virtual ~Vehicle() {}
};

class Car : public Vehicle {
public:
    Car(string name, string number) : Vehicle(name, number) {}

    void displayDetails() override {
        cout << "Car Details" << endl;
        Vehicle::displayDetails();
    }

    void saveDetails(fstream& file) override {
        file << "Car" << "\n";
        Vehicle::saveDetails(file);
    }
};

class Bike : public Vehicle {
public:
    Bike(string name, string number) : Vehicle(name, number) {}

    void displayDetails() override {
        cout << "Bike Details" << endl;
        Vehicle::displayDetails();
    }

    void saveDetails(fstream& file) override {
        file << "Bike" << "\n";
        Vehicle::saveDetails(file);
    }
};

class Bus : public Vehicle {
public:
    Bus(string name, string number) : Vehicle(name, number) {}

    void displayDetails() override {
        cout << "Bus Details" << endl;
        Vehicle::displayDetails();
    }

    void saveDetails(fstream& file) override {
        file << "Bus" << "\n";
        Vehicle::saveDetails(file);
    }
};

class Truck : public Vehicle {
public:
    Truck(string name, string number) : Vehicle(name, number) {}

    void displayDetails() override {
        cout << "Truck Details" << endl;
        Vehicle::displayDetails();
    }

    void saveDetails(fstream& file) override {
        file << "Truck" << "\n";
        Vehicle::saveDetails(file);
    }
};

void menu();
void enter();
void display();
void remove();
void del();
bool login();
void registerUser();

int main() {
    int choice;
    cout << "1. Register" << endl;
    cout << "2. Login" << endl;
    cout << "Enter Your Choice: "<<endl;
    cin >> choice;

    switch (choice) {
    case 1:
        registerUser();
        break;
    case 2:
        if (login()) {
            menu();
        }
        break;
    default:
        cout << "Invalid choice! Please try again." << endl;
        main();
        break;
    }

    return 0;
}

void registerUser() {
    string username, password;
    cout << "REGISTER" << endl;
    cout << "Enter Username: "<<endl;
    cin >> username;
    cout << "Enter Password: "<<endl;
    cin >> password;

    fstream file;
    file.open("users.txt", ios::out | ios::app);
    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }

    file << username << "\n" << password << "\n";
    file.close();

    cout << "Registration successful! You can now log in." << endl;
    main();
}

bool login() {
    string username, password;
    cout << "LOGIN" << endl;
    cout << "Username: "<<endl;
    cin >> username;
    cout << "Password: "<<endl;
    cin >> password;

    fstream file;
    file.open("users.txt", ios::in);
    if (!file) {
        cout << "Error opening file!" << endl;
        return false;
    }

    string storedUsername, storedPassword;
    while (file >> storedUsername >> storedPassword) {
        if (storedUsername == username && storedPassword == password) {
            cout << "Login successful!" << endl;
            file.close();
            return true;
        }
    }

    file.close();
    cout << "Login failed. Invalid credentials!" << endl;
    return false;
}

void menu() {
    int choice;
    cout << "VEHICLES PARKING SYSTEM" << endl;
    cout << "1. Enter Vehicle" << endl;
    cout << "2. Display Vehicles" << endl;
    cout << "3. Remove Vehicle" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter Your Choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        enter();
        break;
    case 2:
        display();
        break;
    case 3:
        remove();
        break;
    case 4:
        del();
        break;
    default:
        cout << "Invalid choice! Please try again." << endl;
        menu();
        break;
    }
}

void enter() {
    int choice;
    fstream file;
    file.open("entry.txt", ios::out | ios::app);
    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }

    cout << "VEHICLE ENTRY" << endl;
    cout << "1. Car" << endl;
    cout << "2. Bike" << endl;
    cout << "3. Bus" << endl;
    cout << "4. Truck" << endl;
    cin >> choice;

    switch (choice) {
    case 1: {
        string name, number;
        cout << "Enter Car Name: ";
        cin >> name;
        cout << "Enter Car Number: ";
        cin >> number;

        Car car(name, number);
        car.saveDetails(file);

        cout << "New car has been added!" << endl;
        break;
    }
    case 2: {
        string name, number;
        cout << "Enter Bike Name: ";
        cin >> name;
        cout << "Enter Bike Number: ";
        cin >> number;

        Bike bike(name, number);
        bike.saveDetails(file);

        cout << "New bike has been added!" << endl;
        break;
    }
    case 3: {
        string name, number;
        cout << "Enter Bus Name: ";
        cin >> name;
        cout << "Enter Bus Number: ";
        cin >> number;

        Bus bus(name, number);
        bus.saveDetails(file);

        cout << "New bus has been added!" << endl;
        break;
    }
    case 4: {
        string name, number;
        cout << "Enter Truck Name: ";
        cin >> name;
        cout << "Enter Truck Number: ";
        cin >> number;

        Truck truck(name, number);
        truck.saveDetails(file);

        cout << "New truck has been added!" << endl;
        break;
    }
    default:
        cout << "Invalid choice! Please try again." << endl;
        break;
    }

    file.close();
    cout << "Press any key to continue...";
    cin.ignore();
    cin.get();
    menu();
}

void display() {
    fstream file;
    file.open("entry.txt", ios::in);
    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line == "Car" || line == "Bike" || line == "Bus" || line == "Truck") {
            string type = line;
            string name;
            string number;
            getline(file, name);
            getline(file, number);

            if (type == "Car") {
                Car car(name, number);
                car.displayDetails();
            } else if (type == "Bike") {
                Bike bike(name, number);
                bike.displayDetails();
            } else if (type == "Bus") {
                Bus bus(name, number);
                bus.displayDetails();
            } else if (type == "Truck") {
                Truck truck(name, number);
                truck.displayDetails();
            }
        }
    }

    file.close();
    cout << "Press any key to continue...";
    cin.ignore();
    cin.get();
    menu();
}

void remove() {
    string number;
    cout << "Enter Vehicle Number to Remove: ";
    cin >> number;

    fstream file1, file2;
    file1.open("entry.txt", ios::in);
    if (!file1) {
        cout << "Error opening file!" << endl;
        return;
    }

    file2.open("temp.txt", ios::out);
    if (!file2) {
        cout << "Error opening file!" << endl;
        return;
    }

    string line;
    bool found = false;
    while (getline(file1, line)) {
        string vehicleType = line; // Read vehicle type (Car, Bike, Bus, Truck)
        string name;
        string vehicleNumber;

        getline(file1, name);
        getline(file1, vehicleNumber);

        if (vehicleNumber == number) {
            found = true;
            cout << "Vehicle removed successfully!" << endl;
            // Skip the lines as this is the vehicle to be removed
        } else {
            // Write the vehicle back to the temp file
            file2 << vehicleType << "\n";
            file2 << name << "\n";
            file2 << vehicleNumber << "\n";
        }
    }

    if (!found) {
        cout << "Vehicle not found!" << endl;
    }

    file1.close();
    file2.close();

    remove("entry.txt");
    rename("temp.txt", "entry.txt");

    cout << "Press any key to continue...";
    cin.ignore();
    cin.get();
    menu();
}

void del() {
    cout << "Exiting the program. Goodbye!" << endl;
    exit(0); // Exit the program
}
