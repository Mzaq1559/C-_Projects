#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <regex>
using namespace std;

// ======================== Helper Functions ========================
bool validateString(const string &s)
{
    return !s.empty() && all_of(s.begin(), s.end(), [](char c)
                                { return isalpha(c) || isspace(c); });
}

bool validateEmail(const string &email)
{
    return email.find('@') != string::npos && email.find('.') != string::npos;
}

bool validatePhone(const string &phone)
{
    return phone.length() >= 10 && all_of(phone.begin(), phone.end(), [](char c)
                                          { return isdigit(c) || c == '-' || c == ' '; });
}

bool validateDate(const string &date)
{
    regex datePattern("\\d{4}-\\d{2}-\\d{2}");
    if (!regex_match(date, datePattern))
        return false;

    int year, month, day;
    char dash;
    stringstream ss(date);
    ss >> year >> dash >> month >> dash >> day;

    if (year < 2025 || month < 1 || month > 12 || day < 1 || day > 31)
        return false;

    time_t now = time(0);
    tm *ltm = localtime(&now);
    int currYear = 1900 + ltm->tm_year;
    int currMonth = 1 + ltm->tm_mon;
    int currDay = ltm->tm_mday;

    if (year < currYear || (year == currYear && month < currMonth) ||
        (year == currYear && month == currMonth && day < currDay))
        return false;

    return true;
}

bool validateTime(const string &time)
{
    regex timePattern("\\d{2}:\\d{2}");
    if (!regex_match(time, timePattern))
        return false;

    int hour, minute;
    char colon;
    stringstream ss(time);
    ss >> hour >> colon >> minute;

    return hour >= 9 && hour <= 18 && minute >= 0 && minute <= 59;
}

string getCurrentDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    stringstream ss;
    ss << (1900 + ltm->tm_year) << "-"
       << setfill('0') << setw(2) << (1 + ltm->tm_mon) << "-"
       << setfill('0') << setw(2) << ltm->tm_mday;
    return ss.str();
}

// ======================== Core Classes ========================
class Car
{
private:
    int id;
    string brand;
    string model;
    int year;
    double price;
    string status;

public:
    Car(int id, string brand, string model, int year, double price, string status)
        : id(id), brand(brand), model(model), year(year), price(price), status(status) {}

    // Getters
    int getId() const { return id; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    string getStatus() const { return status; }

    // Setters
    void setPrice(double newPrice) { price = newPrice; }
    void setStatus(string newStatus) { status = newStatus; }

    void display() const
    {
        cout << left << setw(6) << id
             << setw(15) << brand
             << setw(15) << model
             << setw(6) << year
             << "$" << setw(10) << fixed << setprecision(2) << price
             << setw(12) << status << endl;
    }
};

class CarInventory
{
private:
    vector<Car> cars;
    string filename = "inventory.csv";

    int generateId()
    {
        return cars.empty() ? 1 : cars.back().getId() + 1;
    }

public:
    CarInventory() { loadInventory(); }

    const vector<Car> &getCars() const { return cars; } // Getter for cars

    void loadInventory()
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "No existing inventory file found. Starting fresh.\n";
            return;
        }

        string line;
        while (getline(file, line))
        {
            vector<string> tokens;
            stringstream ss(line);
            string token;
            while (getline(ss, token, ','))
            {
                tokens.push_back(token);
            }

            if (tokens.size() == 6)
            {
                try
                {
                    cars.emplace_back(stoi(tokens[0]), tokens[1], tokens[2],
                                      stoi(tokens[3]), stod(tokens[4]), tokens[5]);
                }
                catch (const exception &e)
                {
                    cout << "Error parsing line: " << line << "\n";
                }
            }
        }
        file.close();
    }

    void saveInventory()
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            cout << "Error: Could not save inventory to file.\n";
            return;
        }
        for (const auto &car : cars)
        {
            file << car.getId() << "," << car.getBrand() << ","
                 << car.getModel() << "," << car.getYear() << ","
                 << car.getPrice() << "," << car.getStatus() << "\n";
        }
        file.close();
    }

    void displayAvailable()
    {
        cout << "\nAvailable Cars:\n";
        cout << left << setw(6) << "ID" << setw(15) << "Brand" << setw(15) << "Model"
             << setw(6) << "Year" << setw(11) << "Price" << setw(12) << "Status\n";
        cout << string(60, '-') << endl;

        bool found = false;
        for (const auto &car : cars)
        {
            if (car.getStatus() == "Available")
            {
                car.display();
                found = true;
            }
        }
        if (!found)
        {
            cout << "No available cars.\n";
        }
    }

    Car *getCarById(int id)
    {
        for (auto &car : cars)
        {
            if (car.getId() == id)
            {
                return &car;
            }
        }
        return nullptr;
    }

    void addCar()
    {
        string brand, model;
        int year;
        double price;

        cout << "\nEnter details for the car to buy:\n";
        while (true)
        {
            cout << "Brand: ";
            getline(cin, brand);
            if (validateString(brand))
                break;
            cout << "Invalid brand! Use letters and spaces only.\n";
        }

        while (true)
        {
            cout << "Model: ";
            getline(cin, model);
            if (validateString(model))
                break;
            cout << "Invalid model! Use letters and spaces only.\n";
        }

        while (true)
        {
            cout << "Year: ";
            if (cin >> year && year >= 1886 && year <= 2025)
                break;
            cout << "Invalid year! Enter a year between 1886 and 2025.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        while (true)
        {
            cout << "Price: $";
            if (cin >> price && price >= 0)
                break;
            cout << "Invalid price! Enter a non-negative number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cin.ignore();

        cars.emplace_back(generateId(), brand, model, year, price, "Available");
        saveInventory();
        cout << "Car bought and added to inventory successfully!\n";
    }
};

class Customer
{
private:
    string name;
    string email;
    string phone;
    vector<string> purchases;

public:
    void getDetails()
    {
        while (true)
        {
            cout << "Name: ";
            getline(cin, name);
            if (validateString(name))
                break;
            cout << "Invalid name! Use letters and spaces only.\n";
        }

        while (true)
        {
            cout << "Email: ";
            getline(cin, email);
            if (validateEmail(email))
                break;
            cout << "Invalid email! Must contain '@' and a domain.\n";
        }

        while (true)
        {
            cout << "Phone: ";
            getline(cin, phone);
            if (validatePhone(phone))
                break;
            cout << "Invalid phone! Must be at least 10 digits.\n";
        }
    }

    void addPurchase(const string &carInfo)
    {
        purchases.push_back(carInfo);
    }

    void generateBill(const Car &car)
    {
        ofstream bill("Bill_" + name + "_" + getCurrentDate() + ".txt");
        if (!bill.is_open())
        {
            cout << "Error: Could not generate bill file.\n";
            return;
        }
        bill << "=== Sales Bill ===\n"
             << "Date: " << getCurrentDate() << "\n"
             << "Customer: " << name << "\n"
             << "Email: " << email << "\n"
             << "Phone: " << phone << "\n"
             << "Car: " << car.getBrand() << " " << car.getModel() << "\n"
             << "Price: $" << fixed << setprecision(2) << car.getPrice() << "\n"
             << "Status: Paid in Full\n";
        bill.close();
        cout << "Bill generated: Bill_" << name << "_" << getCurrentDate() << ".txt\n";
    }

    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
};

// ======================== Test Drive Booking ========================
class TestDriveBooking
{
private:
    string filename = "test_drives.txt";

public:
    void bookTestDrive(CarInventory &inventory)
    {
        inventory.displayAvailable();
        int carId;
        cout << "Enter car ID for test drive: ";
        if (!(cin >> carId))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }
        cin.ignore();

        Car *car = inventory.getCarById(carId);
        if (!car || car->getStatus() != "Available")
        {
            cout << "Car not available for test drive!\n";
            return;
        }

        Customer customer;
        cout << "\nEnter customer details for the test drive:\n";
        customer.getDetails();

        string date, time;
        while (true)
        {
            cout << "Test drive date (YYYY-MM-DD): ";
            getline(cin, date);
            if (validateDate(date))
                break;
            cout << "Invalid date! Use YYYY-MM-DD format, not in the past.\n";
        }

        while (true)
        {
            cout << "Test drive time (HH:MM, 09:00-18:00): ";
            getline(cin, time);
            if (validateTime(time))
                break;
            cout << "Invalid time! Use HH:MM format, between 09:00 and 18:00.\n";
        }

        ofstream file(filename, ios::app);
        if (!file.is_open())
        {
            cout << "Error: Could not save test drive booking.\n";
            return;
        }
        file << carId << "," << customer.getName() << "," << customer.getEmail() << ","
             << customer.getPhone() << "," << date << "," << time << "\n";
        file.close();

        cout << "\nTest drive booked successfully!\n"
             << "Car: " << car->getBrand() << " " << car->getModel() << "\n"
             << "Customer: " << customer.getName() << "\n"
             << "Date: " << date << "\n"
             << "Time: " << time << "\n";
    }
};

// ======================== Main Program ========================
void displayMainMenu()
{
    cout << "\nCar Showroom Management System\n"
         << "1. View Available Cars\n"
         << "2. Sell Car\n"
         << "3. Buy Car\n"
         << "4. Generate Reports\n"
         << "5. Book a Test Drive\n"
         << "6. Exit\n"
         << "Enter choice: ";
}

void sellCarProcess(CarInventory &inventory)
{
    inventory.displayAvailable();
    int carId;
    cout << "Enter car ID to sell: ";
    if (!(cin >> carId))
    {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cin.ignore();

    Car *car = inventory.getCarById(carId);
    if (!car || car->getStatus() != "Available")
    {
        cout << "Car not available!\n";
        return;
    }

    Customer customer;
    cout << "\nEnter customer details for the sale:\n";
    customer.getDetails();

    car->setStatus("Sold");
    inventory.saveInventory();
    customer.addPurchase(car->getBrand() + " " + car->getModel());
    customer.generateBill(*car);
    cout << "Car sold successfully!\n";
}

void generateReports(const CarInventory &inventory)
{
    int available = 0, sold = 0;
    double totalValue = 0, totalRevenue = 0;

    for (const auto &car : inventory.getCars())
    {
        if (car.getStatus() == "Available")
        {
            available++;
            totalValue += car.getPrice();
        }
        else if (car.getStatus() == "Sold")
        {
            sold++;
            totalRevenue += car.getPrice();
        }
    }

    cout << "\n=== Showroom Report ===\n"
         << "Available Cars: " << available << "\n"
         << "Sold Cars: " << sold << "\n"
         << "Total Inventory Value: $" << fixed << setprecision(2) << totalValue << "\n"
         << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << "\n";
}

int main()
{
    CarInventory inventory;
    TestDriveBooking testDrive;
    int choice;

    do
    {
        displayMainMenu();
        if (!(cin >> choice))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore();

        switch (choice)
        {
        case 1:
            inventory.displayAvailable();
            break;
        case 2:
            sellCarProcess(inventory);
            break;
        case 3:
            inventory.addCar();
            break;
        case 4:
            generateReports(inventory);
            break;
        case 5:
            testDrive.bookTestDrive(inventory);
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}