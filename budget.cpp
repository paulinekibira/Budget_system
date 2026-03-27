#include <iostream>
#include <string>
#include <vector>
using namespace std;

// simple error class for handling issues
class BudgetError {
public:
    string msg;

    BudgetError(string m) {
        msg = m;
    }
};

// base class for all categories
class Category {
protected:
    string name;
    double budget;
    double spent;
    bool done;

public:
    // default constructor
    Category() {
        name = "none";
        budget = 0;
        spent = 0;
        done = false;
    }

    // functions to be implemented by child classes
    virtual void setBudget(double amount) = 0;
    virtual bool spend(double amount) = 0;
    virtual void show() = 0;

    // getters
    double getSpent() {
        return spent;
    }

    bool isDone() {
        return done;
    }
};

// savings class
class Savings : public Category {
private:
    double minAmount; // must reach at least 90%

public:
    Savings() {
        name = "Savings";
    }

    // set savings target
    void setBudget(double amount) {
        if (amount < 0)
            throw BudgetError("invalid savings amount");

        budget = amount;
        spent = 0;
        minAmount = amount * 0.9;
        done = false;
    }

    // saving money
    bool spend(double amount) {
        if (amount <= 0)
            throw BudgetError("enter valid amount");

        spent = amount;

        if (spent >= minAmount) {
            done = true;
            return true;
        } else {
            throw BudgetError("you saved too little");
        }
    }

    // display savings
    void show() {
        cout << "\nSavings target: KSh " << budget;
        cout << "\nSaved: KSh " << spent;
        cout << "\nStatus: " << (done ? "Done" : "Not done") << endl;
    }
};

// household class
class Household : public Category {
private:
    vector<string> items;
    vector<double> costs;
    double minAmount;

public:
    Household() {
        name = "Household";
    }

    // set budget
    void setBudget(double amount) {
        if (amount < 0)
            throw BudgetError("invalid household budget");

        budget = amount;
        spent = 0;
        minAmount = amount * 0.9;
        done = false;

        items.clear();
        costs.clear();
    }

    // validation
    bool spend(double amount) {
        if (amount <= 0)
            throw BudgetError("invalid expense");

        return true;
    }

    // add expense
    void add(string item, double amount) {
        items.push_back(item);
        costs.push_back(amount);

        spent += amount;

        if (spent >= minAmount)
            done = true;
    }

    // display expenses
    void show() {
        cout << "\nHousehold budget: KSh " << budget;
        cout << "\nSpent: KSh " << spent;

        cout << "\nItems:\n";
        for (int i = 0; i < items.size(); i++) {
            cout << items[i] << " - KSh " << costs[i] << endl;
        }

        cout << "Status: " << (done ? "Done" : "Not done") << endl;
    }
};

// leisure class
class Leisure : public Category {
private:
    double daily;
    double todayMoney;
    bool locked;
    int day;

public:
    Leisure() {
        name = "Leisure";
        locked = true;
        day = 1;
    }

    // set leisure budget
    void setBudget(double amount) {
        budget = amount;
        spent = 0;

        daily = budget / 30; // daily limit
        todayMoney = daily;

        done = false;
    }

    // spend on leisure
    bool spend(double amount) {
        if (locked)
            throw BudgetError("leisure is locked");

        if (amount > todayMoney)
            throw BudgetError("too much for today");

        spent += amount;
        todayMoney -= amount;

        return true;
    }

    // next day reset
    void nextDay() {
        day++;
        todayMoney = daily;
    }

    // lock or unlock
    void setLock(bool x) {
        locked = x;
    }

    // display leisure
    void show() {
        cout << "\nLeisure budget: KSh " << budget;
        cout << "\nSpent: KSh " << spent;
        cout << "\nToday left: KSh " << todayMoney;
        cout << "\nStatus: " << (locked ? "Locked" : "Open") << endl;
    }
};

// main controller
class Manager {
private:
    double salary;

    Savings s;
    Household h;
    Leisure l;

public:
    Manager(double sal) {
        if (sal <= 0)
            throw BudgetError("invalid salary");

        salary = sal;

        // split salary
        s.setBudget(salary * 0.2);
        h.setBudget(salary * 0.6);
        l.setBudget(salary * 0.2);
    }

    // check if leisure can be unlocked
    void check() {
        if (s.isDone() && h.isDone())
            l.setLock(false);
        else
            l.setLock(true);
    }

    // savings action
    void doSavings(double amt) {
        try {
            s.spend(amt);
            cout << "Savings recorded\n";
        } catch (BudgetError e) {
            cout << e.msg << endl;
        }

        check();
    }

    // household action
    void doHouse(string item, double amt) {
        try {
            h.spend(amt);
            h.add(item, amt);
            cout << "Expense added\n";
        } catch (BudgetError e) {
            cout << e.msg << endl;
        }

        check();
    }

    // leisure action
    void doLeisure(double amt) {
        try {
            l.spend(amt);
            cout << "Enjoy your activity\n";
        } catch (BudgetError e) {
            cout << e.msg << endl;
        }
    }

    // full report
    void report() {
        cout << "\n--- FULL REPORT ---\n";
        s.show();
        h.show();
        l.show();
    }
};

int main() {
    double salary;

    cout << "Enter your monthly salary (KSh): ";
    cin >> salary;

    try {
        Manager m(salary);

        int choice;

        // simple menu
        while (true) {
            cout << "\n1 Savings\n2 Household\n3 Leisure\n4 Report\n5 Exit\n";
            cin >> choice;

            if (choice == 1) {
                double x;
                cout << "Amount (KSh): ";
                cin >> x;
                m.doSavings(x);
            }
            else if (choice == 2) {
                string item;
                double x;

                cout << "Item: ";
                cin >> item;

                cout << "Cost (KSh): ";
                cin >> x;

                m.doHouse(item, x);
            }
            else if (choice == 3) {
                double x;
                cout << "Cost (KSh): ";
                cin >> x;
                m.doLeisure(x);
            }
            else if (choice == 4) {
                m.report();
            }
            else if (choice == 5) {
                break;
            }
        }

    } catch (BudgetError e) {
        cout << e.msg;
    }

    return 0;
}
