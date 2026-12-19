/*
 * CAFE BILLING SYSTEM - OOPM Mini Project
 *
 * OOP concepts used:
 *  1. Encapsulation  - private data + getters/setters
 *  2. Abstraction    - MenuItem is an abstract class
 *  3. Inheritance    - Beverage, Food, Dessert -> MenuItem     (hierarchical)
 *                      ColdBeverage -> Beverage -> MenuItem    (multilevel)
 *                      MemberCustomer -> Customer              (single)
 *  4. Polymorphism   - Function overloading : addItem()
 *                      Virtual functions    : getFinalPrice(), getDiscount()
 */

#include <iostream>
#include <string>
using namespace std;

// ------------------------------------------------------------
// Base class (ABSTRACT) : MenuItem
// ------------------------------------------------------------
class MenuItem
{
private:                        // Encapsulation: data is private
    int id;
    string name;
    double price;

public:
    MenuItem(int i, string n, double p)
    {
        id = i;
        name = n;
        price = p;
    }

    int getId() { return id; }
    string getName() { return name; }
    double getPrice() { return price; }

    void setPrice(double p)
    {
        if (p > 0)
            price = p;
    }

    // pure virtual functions -> makes the class abstract
    virtual double getFinalPrice() = 0;
    virtual string getType() = 0;

    virtual ~MenuItem() {}

    void display()
    {
        cout << id << ". " << name << " - Rs. " << getFinalPrice()
             << " (" << getType() << ")" << endl;
    }
};

// ------------------------------------------------------------
// Beverage : no extra charge
// ------------------------------------------------------------
class Beverage : public MenuItem
{
public:
    Beverage(int i, string n, double p) : MenuItem(i, n, p) {}

    double getFinalPrice() { return getPrice(); }
    string getType() { return "Beverage"; }
};

// ------------------------------------------------------------
// ColdBeverage : derived from Beverage (multilevel inheritance)
// adds Rs. 10 ice charge
// ------------------------------------------------------------
class ColdBeverage : public Beverage
{
public:
    ColdBeverage(int i, string n, double p) : Beverage(i, n, p) {}

    double getFinalPrice() { return Beverage::getFinalPrice() + 10; }
    string getType() { return "Cold Beverage"; }
};

// ------------------------------------------------------------
// Food : 5% tax
// ------------------------------------------------------------
class Food : public MenuItem
{
public:
    Food(int i, string n, double p) : MenuItem(i, n, p) {}

    double getFinalPrice() { return getPrice() * 1.05; }
    string getType() { return "Food"; }
};

// ------------------------------------------------------------
// Dessert : 10% tax
// ------------------------------------------------------------
class Dessert : public MenuItem
{
public:
    Dessert(int i, string n, double p) : MenuItem(i, n, p) {}

    double getFinalPrice() { return getPrice() * 1.10; }
    string getType() { return "Dessert"; }
};

// ------------------------------------------------------------
// Customer (base class) and MemberCustomer (derived class)
// ------------------------------------------------------------
class Customer
{
private:
    string name;

public:
    Customer(string n) { name = n; }
    string getName() { return name; }

    // normal customer: 0% discount
    virtual double getDiscount() { return 0; }
    virtual string getType() { return "Regular Customer"; }
    virtual ~Customer() {}
};

class MemberCustomer : public Customer
{
public:
    MemberCustomer(string n) : Customer(n) {}

    // member: 10% discount (function overriding)
    double getDiscount() { return 10; }
    string getType() { return "Member"; }
};

// ------------------------------------------------------------
// Order : stores the items selected by the customer
// ------------------------------------------------------------
class Order
{
private:
    MenuItem* items[50];
    int qty[50];
    int count;

public:
    Order() { count = 0; }

    // Function overloading (two functions, same name)
    void addItem(MenuItem* item)
    {
        addItem(item, 1);
    }

    void addItem(MenuItem* item, int q)
    {
        if (count >= 50)
        {
            cout << "Order is full!" << endl;
            return;
        }
        items[count] = item;
        qty[count] = q;
        count++;
        cout << ">> " << q << " x " << item->getName() << " added!" << endl;
    }

    bool isEmpty() { return count == 0; }

    double getTotal()
    {
        double total = 0;
        for (int i = 0; i < count; i++)
            total = total + items[i]->getFinalPrice() * qty[i];
        return total;
    }

    void showOrder()
    {
        if (count == 0)
        {
            cout << "Your order is empty." << endl;
            return;
        }
        cout << "\n----- YOUR ORDER -----" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << items[i]->getName() << " x " << qty[i]
                 << " = Rs. " << items[i]->getFinalPrice() * qty[i] << endl;
        }
        cout << "Total: Rs. " << getTotal() << endl;
    }

    void printBill(Customer* c)
    {
        double total = getTotal();
        double discount = total * c->getDiscount() / 100;

        cout << "\n==============================" << endl;
        cout << "      CAFE CODE & COFFEE      " << endl;
        cout << "==============================" << endl;
        cout << "Customer : " << c->getName() << " (" << c->getType() << ")" << endl;
        cout << "------------------------------" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << items[i]->getName() << " x " << qty[i]
                 << " = Rs. " << items[i]->getFinalPrice() * qty[i] << endl;
        }
        cout << "------------------------------" << endl;
        cout << "Total    : Rs. " << total << endl;
        cout << "Discount : Rs. " << discount << " (" << c->getDiscount() << "%)" << endl;
        cout << "------------------------------" << endl;
        cout << "TO PAY   : Rs. " << total - discount << endl;
        cout << "==============================" << endl;
        cout << "   Thank you! Visit again :)  " << endl;
    }
};

// ------------------------------------------------------------
// reads a number safely (if user types a letter, returns 0)
// ------------------------------------------------------------
int readNumber()
{
    int x;
    cin >> x;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(100, '\n');
        return 0;
    }
    return x;
}

// ------------------------------------------------------------
// main
// ------------------------------------------------------------
int main()
{
    const int N = 11;
    MenuItem* menu[N];

    // base class pointer -> child class objects (polymorphism)
    menu[0]  = new Beverage(1, "Tea", 20);
    menu[1]  = new Beverage(2, "Coffee", 40);
    menu[2]  = new ColdBeverage(3, "Cold Coffee", 80);
    menu[3]  = new ColdBeverage(4, "Lemon Iced Tea", 60);
    menu[4]  = new Food(5, "Sandwich", 60);
    menu[5]  = new Food(6, "Burger", 80);
    menu[6]  = new Food(7, "Pasta", 120);
    menu[7]  = new Food(8, "French Fries", 100);
    menu[8]  = new Dessert(9, "Brownie", 90);
    menu[9]  = new Dessert(10, "Ice Cream", 50);
    menu[10] = new Dessert(11, "Pastry", 70);

    cout << "===== WELCOME TO CAFE CODE & COFFEE =====" << endl;

    string name;
    char ch;
    cout << "Enter customer name (one word): ";
    cin >> name;
    cout << "Is the customer a member? (y/n): ";
    cin >> ch;

    Customer* cust;
    if (ch == 'y' || ch == 'Y')
        cust = new MemberCustomer(name);
    else
        cust = new Customer(name);

    Order order;
    int choice;

    do
    {
        cout << "\n====== MAIN MENU ======" << endl;
        cout << "1. Show menu" << endl;
        cout << "2. Add item to order" << endl;
        cout << "3. Show my order" << endl;
        cout << "4. Generate bill" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        choice = readNumber();

        if (choice == 1)
        {
            cout << "\n------ MENU ------" << endl;
            for (int i = 0; i < N; i++)
                menu[i]->display();
        }
        else if (choice == 2)
        {
            cout << "Enter item number (1-" << N << "): ";
            int id = readNumber();
            if (id < 1 || id > N)
            {
                cout << "Invalid item number!" << endl;
            }
            else
            {
                cout << "Enter quantity: ";
                int q = readNumber();
                if (q < 1)
                    cout << "Invalid quantity!" << endl;
                else
                    order.addItem(menu[id - 1], q);
            }
        }
        else if (choice == 3)
        {
            order.showOrder();
        }
        else if (choice == 4)
        {
            if (order.isEmpty())
            {
                cout << "Order is empty! Add some items first." << endl;
            }
            else
            {
                order.printBill(cust);
                choice = 5;         // bill done, so exit
            }
        }
        else if (choice != 5)
        {
            cout << "Wrong choice! Enter 1 to 5." << endl;
        }

    } while (choice != 5);

    // free memory
    for (int i = 0; i < N; i++)
        delete menu[i];
    delete cust;

    cout << "\nBye!" << endl;
    return 0;
}