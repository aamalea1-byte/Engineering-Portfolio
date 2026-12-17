#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

class Employee {
private:
    string name;
    string jobTitle;
    double hourlyWage;

public:
    Employee(string employeeName, string employeeJobTitle, double wage) {
        name = employeeName;
        jobTitle = employeeJobTitle;
        setWages(wage);
    }

    string getName() const {
        return name;
    }

    string getJobTitle() const {
        return jobTitle;
    }

    double getWages() const {
        return hourlyWage;
    }

    void setName(string employeeName) {
        name = employeeName;
    }

    void setJobTitle(string employeeJobTitle) {
        jobTitle = employeeJobTitle;
    }

    void setWages(double wages) {
        if (wages >= 0) {
            hourlyWage = wages;
        }
        else {
            cout << "Invalid wage. Wage cannot be negative." << endl;
            hourlyWage = 0;
        }
    }
};

void printEmployees(const vector<Employee>& employees) {
    cout << "\n===== Employee List =====\n";

    for (const Employee& employee : employees) {
        cout << "Name: " << employee.getName() << endl;
        cout << "Job Title: " << employee.getJobTitle() << endl;
        cout << fixed << setprecision(2);
        cout << "Hourly Wage: $" << employee.getWages() << endl;
        cout << "--------------------------\n";
    }
}

void calculateTotalWages(const vector<Employee>& employees) {
    double totalWages = 0.0;

    cout << "\n===== Calculate Total Wages =====\n";

    for (const Employee& employee : employees) {
        double hoursWorked;

        while (true) {
            cout << "Enter hours worked for "
                 << employee.getName()
                 << ": ";

            cin >> hoursWorked;

            if (cin.fail()) {
                cout << "Invalid input. Please enter a number." << endl;

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else if (hoursWorked < 0) {
                cout << "Hours worked cannot be negative." << endl;
            }
            else {
                break;
            }
        }

        double employeePay = hoursWorked * employee.getWages();

        totalWages += employeePay;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal wages for the week: $"
         << totalWages
         << endl;
}

int main() {
    vector<Employee> employees;

    employees.push_back(Employee("John Smith", "Manager", 30.00));
    employees.push_back(Employee("Sarah Johnson", "Engineer", 27.50));
    employees.push_back(Employee("Michael Brown", "Technician", 22.75));
    employees.push_back(Employee("Emily Davis", "Accountant", 25.00));
    employees.push_back(Employee("David Wilson", "Sales Associate", 18.50));

    cout << "Welcome to the Employee Database!" << endl;
    cout << "This program stores employee information and "
         << "calculates the total weekly wages." << endl;

    int choice;

    while (true) {
        cout << "\n===== Employee Database =====\n";
        cout << "1. Print list of employees\n";
        cout << "2. Calculate total wages\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input. Please enter 1, 2, or 3." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        if (choice == 1) {
            printEmployees(employees);
        }
        else if (choice == 2) {
            calculateTotalWages(employees);
        }
        else if (choice == 3) {
            cout << "Exiting Employee Database. Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid option. Please enter 1, 2, or 3." << endl;
        }
    }

    return 0;
}
