#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

// base class
class Transaction {
protected:
    double amount;
    string phone;

public:
 
    Transaction() {
        amount = 0;
        phone = "00000000000";
    }

   
    Transaction(double a, string p) {
        setAmount(a);
        setPhone(p);
    }

    
    Transaction(double a) {
        amount = a;
        phone = "03000000000";
    }

    void setAmount(double a) {
        if (a > 0) amount = a;
        else amount = 0;
    }

    void setPhone(string p) {
        if (p.length() == 11 && p[0] == '0' && p[1] == '3')
            phone = p;
        else
            phone = "Invalid";
    }

    virtual double commission() = 0;
    virtual void display() = 0;

    virtual ~Transaction() {
        ofstream file("audit_log.txt", ios::app);
        file << "Destroyed Transaction | Amount: " << amount << endl;
        file.close();
    }
};

// child class 1

class MobileLoad : public Transaction {
public:
    MobileLoad() : Transaction() {}

    MobileLoad(double a, string p) : Transaction(a, p) {}

    MobileLoad(double a) : Transaction(a) {}

    double commission() {
        double c = amount * 0.025;
        if (c < 2) c = 2;
        return floor(c);
    }

    void display() {
        cout << "MobileLoad | Amount: " << amount
             << " | Commission: " << commission() << endl;
    }
};

// child class 2

class EasyPaisa : public Transaction {
    string direction; // cash-in / cash-out

public:
    EasyPaisa() : Transaction() {
        direction = "cash-in";
    }

    EasyPaisa(double a, string p, string d)
        : Transaction(a, p) {
        direction = d;
    }

    EasyPaisa(double a) : Transaction(a) {
        direction = "cash-in";
    }

    double commission() {
        if (amount <= 1000)
            return 10;
        else if (amount <= 5000)
            return 25;
        else
            return 25 + (amount - 5000) * 0.003;
    }

    void display() {
        cout << "EasyPaisa (" << direction << ") | Amount: "
             << amount << " | Commission: " << commission() << endl;
    }
};

// child class 3

class SIMReplacement : public Transaction {
public:
    SIMReplacement() : Transaction() {}

    SIMReplacement(double a, string p) : Transaction(a, p) {}

    SIMReplacement(double a) : Transaction(a) {}

    double commission() {
        return 250; // fixed
    }

    void display() {
        cout << "SIMReplacement | Amount: " << amount
             << " | Commission: " << commission() << endl;
    }
};


class DailyLedger {
    vector<Transaction*> list;

public:
    void add(Transaction* t) {
        list.push_back(t);
    }

    void printDay() {
        cout << "\n===== DAILY TRANSACTIONS =====\n";
        for (auto t : list) {
            t->display();
        }
    }

    double expectedCash() {
        double total = 0;
        for (auto t : list) {
            total += t->commission();
        }
        return total;
    }

    void closeDay() {
        ofstream file("receipt.txt");
        file << "DAY CLOSED\n";
        file << "Total Commission: " << expectedCash() << endl;
        file.close();
    }

    ~DailyLedger() {
        for (auto t : list) {
            delete t; // destructor triggers logging
        }
    }
};


int main() {

    DailyLedger ledger;
   
    Transaction* t1 = new MobileLoad(500, "03001234567");
    Transaction* t2 = new MobileLoad(100); // convenience constructor

    Transaction* t3 = new EasyPaisa(6000, "03011234567", "cash-out");
    Transaction* t4 = new EasyPaisa(800); // default direction

    Transaction* t5 = new SIMReplacement(250, "03021234567");

    ledger.add(t1);
    ledger.add(t2);
    ledger.add(t3);
    ledger.add(t4);
    ledger.add(t5);

    ledger.printDay();

    cout << "\nExpected Cash: " << ledger.expectedCash() << endl;

    ledger.closeDay();

    return 0;
}