#include <iostream>
#include <vector>
using namespace std;


double slabTax(double amount) {
    if (amount <= 50000) return 0;
    else if (amount <= 100000) return amount * 0.05;
    else return amount * 0.125;
}


class Payable {
public:
    virtual double calculateGrossPay() = 0;
    virtual double calculateTax() = 0;

    virtual string getName() = 0;
    virtual string getCategory() = 0;


    void generatePayslip(string month) {
        cout << "Payslip for " << month << endl;
    }

    void generatePayslip(string start, string end) {
        cout << "Payslip from " << start << " to " << end << endl;
    }

    virtual ~Payable() {}
};


class FixedSalaryStaff : public Payable {
protected:
    string name;
    double salary;

public:
    FixedSalaryStaff(string n, double s) {
        name = n;
        salary = s;
    }

    string getName() {
        return name;
    }
};


class VariablePayStaff : public Payable {
protected:
    string name;

public:
    VariablePayStaff(string n) {
        name = n;
    }

    string getName() {
        return name;
    }
};


class AdminStaff : public FixedSalaryStaff {
public:
    AdminStaff(string n, double s) : FixedSalaryStaff(n, s) {}

    double calculateGrossPay() {
        return salary;
    }

    double calculateTax() {
        return slabTax(salary);
    }

    string getCategory() {
        return "Admin";
    }
};


class JuniorNurse : public FixedSalaryStaff {
public:
    JuniorNurse(string n, double s) : FixedSalaryStaff(n, s) {}

    double calculateGrossPay() {
        return salary;
    }

    double calculateTax() {
        return salary * 0.025;
    }

    string getCategory() {
        return "Junior Nurse";
    }
};


class SalariedDoctor : public FixedSalaryStaff {
    int nights;

public:
    SalariedDoctor(string n, double s, int ngt)
        : FixedSalaryStaff(n, s) {
        nights = ngt;
    }

    double calculateGrossPay() {
        return salary + (nights * 2000);
    }

    double calculateTax() {
        return slabTax(calculateGrossPay());
    }

    string getCategory() {
        return "Salaried Doctor";
    }
};


class SeniorNurse : public FixedSalaryStaff {
    int shifts;
    int experience;

public:
    SeniorNurse(string n, double s, int sh, int exp)
        : FixedSalaryStaff(n, s) {
        shifts = sh;
        experience = exp;
    }

    double calculateGrossPay() {
        double gross = salary + (shifts * 800);
        if (experience > 5)
            gross += 1500;
        return gross;
    }

    double calculateTax() {
        return slabTax(calculateGrossPay());
    }

    string getCategory() {
        return "Senior Nurse";
    }
};

class ConsultantDoctor : public VariablePayStaff {
    int opd;
    double surgery;

public:
    ConsultantDoctor(string n, int o, double s)
        : VariablePayStaff(n) {
        opd = o;
        surgery = s;
    }

    double calculateGrossPay() {
        return (opd * 3500) + (surgery * 0.40);
    }

    double calculateTax() {
        return calculateGrossPay() * 0.15;
    }

    string getCategory() {
        return "Consultant Doctor";
    }
};

class WardBoy : public VariablePayStaff {
    int days;
    double wage;
    bool eid;

public:
    WardBoy(string n, int d, double w, bool e)
        : VariablePayStaff(n) {
        days = d;
        wage = w;
        eid = e;
    }

    double calculateGrossPay() {
        double gross = days * wage;
        if (eid)
            gross += (7 * wage);
        return gross;
    }

    double calculateTax() {
        return 0;
    }

    string getCategory() {
        return "Ward Boy";
    }
};

int main() {

    vector<Payable*> staff;

    // 10 Employees
    staff.push_back(new AdminStaff("Ali", 60000));
    staff.push_back(new JuniorNurse("Sara", 40000));
    staff.push_back(new SalariedDoctor("Ahmed", 80000, 5));
    staff.push_back(new SeniorNurse("Fatima", 50000, 6, 7));
    staff.push_back(new ConsultantDoctor("DrKhan", 20, 200000));
    staff.push_back(new WardBoy("Usman", 25, 1000, true));
    staff.push_back(new AdminStaff("Zara", 120000));
    staff.push_back(new JuniorNurse("Hina", 30000));
    staff.push_back(new SalariedDoctor("Bilal", 45000, 3));
    staff.push_back(new WardBoy("Rashid", 20, 900, false));

    cout << "Name\tCategory\tGross\tTax\tNet\n";

    for (auto emp : staff) {
        double gross = emp->calculateGrossPay();
        double tax = emp->calculateTax();
        double net = gross - tax;

        cout << emp->getName() << "\t"
             << emp->getCategory() << "\t"
             << gross << "\t"
             << tax << "\t"
             << net << "\t" <<endl;
    }

    // free memory
    for (auto emp : staff)
        delete emp;

    return 0;
}