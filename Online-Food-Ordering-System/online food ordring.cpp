#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
using namespace std;
const int MAX_ITEMS = 50;
const int MAX_PIZZAS = 10;
const int MAX_BURGERS = 10;
const int MAX_DRINKS = 10;
const int MAX_COUPONS = 5;
const int MAX_DEALS = 10;
class MenuItem{
public:
string name;
double price;
MenuItem(string n , double p ) : name(n), price(p) {}
virtual void display() const {
    cout << name << " - Rs." << price;
}
virtual string getCategory() const = 0;
};
class Pizza : public MenuItem {
public:
Pizza(string n = "", double p = 0.0) : MenuItem(n, p) {}
string getCategory() const override { return "Pizza"; }
};
class Burger : public MenuItem {
public:
Burger(string n = "", double p = 0.0) : MenuItem(n, p) {}
string getCategory() const override { return "Burger"; }
};
class Drink : public MenuItem {
public:
Drink(string n = "", double p = 0.0) : MenuItem(n, p) {}
string getCategory() const override { 
return "Drink"; }
};
class Coupon {
public:
string code;
double discount;
Coupon(string c = "", double d = 0.0) : code(c), discount(d) {}
};

class Deal {
public:
string description;
double dealPrice;
Deal(string desc = "", double price = 0.0)
: description(desc), dealPrice(price) {}
    void display(int index) const {
        cout << index + 1 << ". " << description << " - Rs." << dealPrice << endl;
    }
};

class Order {
private:
    const MenuItem* items[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    string dealDescriptions[MAX_ITEMS];
    double dealPrices[MAX_ITEMS];
    bool isDeal[MAX_ITEMS];
    int itemCount = 0;
    string appliedCoupon;
    double discount = 0;
public:
    string customerName;
    string deliveryAddress;
    string phoneNumber;
    double subtotal = 0;
    void addItem(const MenuItem* item, int quantity) {
        if (itemCount < MAX_ITEMS) {
            items[itemCount] = item;
            quantities[itemCount] = quantity;
            isDeal[itemCount] = false;
            subtotal += item->price * quantity;
            itemCount++;
        } 
		else {
            cout << "Order limit reached.\n";
        }
    }

    void addDeal(const Deal& deal) {
        if (itemCount < MAX_ITEMS) {
            dealDescriptions[itemCount] = deal.description;
            dealPrices[itemCount] = deal.dealPrice;
            isDeal[itemCount] = true;
            subtotal += deal.dealPrice;
            itemCount++;
        } else {
            cout << "Order limit reached.\n";
        }
    }

    void applyCoupon(const Coupon& coupon) {
        appliedCoupon = coupon.code;
        discount = subtotal * (coupon.discount / 100);
    }

    double getTotal() const {
        return subtotal - discount;
    }

    string getDeliveryTime() const {
        bool hasPizza = false, hasBurger = false;

        for (int i = 0; i < itemCount; i++) {
            if (!isDeal[i] && items[i]) {
                if (items[i]->getCategory() == "Pizza") hasPizza = true;
                if (items[i]->getCategory() == "Burger") hasBurger = true;
            } else if (isDeal[i]) {
                if (dealDescriptions[i].find("pizza") != string::npos) hasPizza = true;
                if (dealDescriptions[i].find("burger") != string::npos) hasBurger = true;
            }
        }

        if (hasPizza && hasBurger) return "45-60 minutes";
        if (hasPizza) return "40-50 minutes";
        if (hasBurger) return "30-40 minutes";
        return "25-35 minutes";
    }

    void saveToFile() const {
        ofstream outFile("order_history.txt");
        if (outFile.is_open()) {
            time_t now = time(0);
            outFile << "Customer: " << customerName << "\n";
            outFile << "Phone: " << phoneNumber << "\n";
            outFile << "Address: " << deliveryAddress << "\n";
            outFile << "Order Time: " << ctime(&now);
            outFile << "Items:\n";

            for (int i = 0; i < itemCount; i++) {
                if (isDeal[i]) {
                    outFile << "Deal: " << dealDescriptions[i] << " - Rs." << dealPrices[i] << "\n";
                } else {
                    outFile << quantities[i] << "x " << items[i]->name << " (Rs." << items[i]->price << " each)\n";
                }
            }

            outFile << "Subtotal: Rs." << subtotal << "\n";
            if (!appliedCoupon.empty()) {
                outFile << "Coupon Applied: " << appliedCoupon << " (Discount: Rs." << discount << ")\n";
            }
            outFile << "Total: Rs." << getTotal() << "\n";
            outFile << "Estimated Delivery: " << getDeliveryTime() << "\n";
            outFile << "----------------------------------------\n";
            outFile.close();
        }
    }

    void displayReceipt() const {
        cout << "\n============ ORDER RECEIPT ============\n";
        cout << "Customer: " << customerName << "\n";
        cout << "Phone: " << phoneNumber << "\n";
        cout << "Delivery Address: " << deliveryAddress << "\n\n";
        cout << "Order Details:\n";

        for (int i = 0; i < itemCount; i++) {
            if (isDeal[i]) {
                cout << "  Deal: " << dealDescriptions[i] << " - Rs." << dealPrices[i] << "\n";
            } else {
                cout << "  " << quantities[i] << "x ";
                items[i]->display();
                cout << "\n";
            }
        }

        cout << "\nSubtotal: Rs." << subtotal << "\n";
        if (!appliedCoupon.empty()) {
            cout << "Coupon Applied: " << appliedCoupon << " (Discount: Rs." << discount << ")\n";
        }
        cout << "Total: Rs." << getTotal() << "\n";
        cout << "Estimated Delivery Time: " << getDeliveryTime() << "\n";
        cout << "=====================================\n";
    }
};

class RestaurantMenu {
private:
    Pizza pizzas[MAX_PIZZAS];
    Burger burgers[MAX_BURGERS];
    Drink drinks[MAX_DRINKS];
    Coupon coupons[MAX_COUPONS];
    Deal deals[MAX_DEALS];

    int pizzaCount = 0, burgerCount = 0, drinkCount = 0, couponCount = 0, dealCount = 0;

public:
    RestaurantMenu() {
        addCoupon(Coupon("WELCOME10", 10));
        addCoupon(Coupon("FOODIE20", 20));
        addCoupon(Coupon("HUNGRY15", 15));
        loadMenuFromFile("menu.text");

        // Add hardcoded deals
        addDeal(Deal("1 Margherita Pizza + 2 Cheese Burgers + 2 Cola", 700));
        addDeal(Deal("1 Pepperoni Pizza + 1 Vegetarian Pizza + 2 Cola", 1100));
        addDeal(Deal("3 Chicken Burgers + 2 Lemonade", 750));
        addDeal(Deal("5 Veggie Burgers + 5 Cola", 1050));
        addDeal(Deal("2 Pepperoni Pizzas + 3 Cheese Burgers + 2 Cola", 1800));
    }

    void addPizza(const Pizza& p) {
        if (pizzaCount < MAX_PIZZAS) pizzas[pizzaCount++] = p;
    }

    void addBurger(const Burger& b) {
        if (burgerCount < MAX_BURGERS) burgers[burgerCount++] = b;
    }

    void addDrink(const Drink& d) {
        if (drinkCount < MAX_DRINKS) drinks[drinkCount++] = d;
    }

    void addCoupon(const Coupon& c) {
        if (couponCount < MAX_COUPONS) coupons[couponCount++] = c;
    }

    void addDeal(const Deal& d) {
        if (dealCount < MAX_DEALS) deals[dealCount++] = d;
    }

    void loadMenuFromFile(const string& filename) {
        ifstream inFile(filename);
        if (!inFile) {
            addPizza(Pizza("Margherita", 500));
            addPizza(Pizza("Pepperoni", 600));
            addPizza(Pizza("Vegetarian", 550));
            addBurger(Burger("Cheeseburger", 200));
            addBurger(Burger("Chicken Burger", 250));
            addBurger(Burger("Veggie Burger", 180));
            addDrink(Drink("Cola", 50));
            addDrink(Drink("Lemonade", 40));
            addDrink(Drink("Water", 20));
            return;
        }

        string category, name;
        double price;

        while (inFile >> category) {
            inFile.ignore();
            getline(inFile, name);
            inFile >> price;

            if (category == "Pizza") addPizza(Pizza(name, price));
            else if (category == "Burger") addBurger(Burger(name, price));
            else if (category == "Drink") addDrink(Drink(name, price));
        }

        inFile.close();
    }

    void showMenu() const {
        cout << "\n===== TODAY'S MENU =====\n\n";

        cout << "Pizzas:\n";
        for (int i = 0; i < pizzaCount; i++) {
            cout << i + 1 << ". ";
            pizzas[i].display();
            cout << endl;
        }

        cout << "\nBurgers:\n";
        for (int i = 0; i < burgerCount; i++) {
            cout << i + 1 << ". ";
            burgers[i].display();
            cout << endl;
        }

        cout << "\nDrinks:\n";
        for (int i = 0; i < drinkCount; i++) {
            cout << i + 1 << ". ";
            drinks[i].display();
            cout << endl;
        }

        cout << "\nDeals:\n";
        for (int i = 0; i < dealCount; i++) {
            deals[i].display(i);
        }
    }

    void displayCoupons() const {
        cout << "\nAvailable Coupons:\n";
        for (int i = 0; i < couponCount; i++) {
            cout << coupons[i].code << " - " << coupons[i].discount << "% off\n";
        }
    }

    const Pizza* getPizza(int index) const {
        return (index >= 0 && index < pizzaCount) ? &pizzas[index] : nullptr;
    }

    const Burger* getBurger(int index) const {
        return (index >= 0 && index < burgerCount) ? &burgers[index] : nullptr;
    }

    const Drink* getDrink(int index) const {
        return (index >= 0 && index < drinkCount) ? &drinks[index] : nullptr;
    }

    bool isValidCoupon(const string& code) const {
        for (int i = 0; i < couponCount; i++) {
            if (coupons[i].code == code) return true;
        }
        return false;
    }

    Coupon getCoupon(const string& code) const {
        for (int i = 0; i < couponCount; i++) {
            if (coupons[i].code == code) return coupons[i];
        }
        return Coupon();
    }

    const Deal* getDeal(int index) const {
        return (index >= 0 && index < dealCount) ? &deals[index] : nullptr;
    }
};

int main() {
    RestaurantMenu menu;
    Order order;

    cout << "=====================================\n";
    cout << "    WELCOME TO FOOD ORDERING SYSTEM\n";
    cout << "=====================================\n\n";

    cout << "Enter your name: ";
    getline(cin, order.customerName);

    cout << "Enter delivery address: ";
    getline(cin, order.deliveryAddress);

    do {
        cout << "Enter phone number (digits only): ";
        getline(cin, order.phoneNumber);
    } while (order.phoneNumber.empty() || order.phoneNumber.find_first_not_of("0123456789") != string::npos);

    char more;
    do {
        menu.showMenu();
        menu.displayCoupons();

        int category;
        while (true) {
            cout << "\nChoose category (1-Pizza, 2-Burger, 3-Drink, 4-Deal): ";
            if (cin >> category && category >= 1 && category <= 4) break;
            else {
                cout << "Invalid input. Please enter a number between 1 and 4.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }

        int item;
        if (category == 4) {
            while (true) {
                cout << "Choose deal number: ";
                if (cin >> item && menu.getDeal(item - 1)) break;
                else {
                    cout << "Invalid deal selection. Try again.\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }
            order.addDeal(*menu.getDeal(item - 1));
        } else {
            while (true) {
                cout << "Choose item number: ";
                if (cin >> item && item >= 1) break;
                else {
                    cout << "Invalid item number. Try again.\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }

            int quantity;
            while (true) {
                cout << "Enter quantity: ";
                if (cin >> quantity && quantity > 0) break;
                else {
                    cout << "Invalid quantity. Please enter a positive number.\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }

            const MenuItem* selectedItem = nullptr;
            if (category == 1) selectedItem = menu.getPizza(item - 1);
            else if (category == 2) selectedItem = menu.getBurger(item - 1);
            else if (category == 3) selectedItem = menu.getDrink(item - 1);

            if (selectedItem) order.addItem(selectedItem, quantity);
            else cout << "Selected item doesn't exist.\n";
        }

        cout << "Add more items? (y/n): ";
        cin >> more;
        cin.ignore(1000, '\n');
    } while (more == 'y' || more == 'Y');

    char useCoupon;
    cout << "Do you have a coupon code? (y/n): ";
    cin >> useCoupon;
    cin.ignore(1000, '\n');

    if (useCoupon == 'y' || useCoupon == 'Y') {
        string couponCode;
        cout << "Enter coupon code: ";
        getline(cin, couponCode);
        if (menu.isValidCoupon(couponCode)) {
            order.applyCoupon(menu.getCoupon(couponCode));
            cout << "Coupon applied successfully!\n";
        } else {
            cout << "Invalid coupon code.\n";
        }
    }

    order.saveToFile();
    order.displayReceipt();

    cout << "\nThank you for your order! Your food is on the way.\n";
    return 0;
}
