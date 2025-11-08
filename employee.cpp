#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    string name;
    int id;
    double salary;

    static int employeeCount;
    static const string companyName;

public:
    // Constructor with initializer list
    Employee(const string& name = "Unknown", int id = 0, double salary = 0.0)
        : name(name), id(id), salary(salary) {
        cout << "Employee created: " << this->name << endl;
        employeeCount++;
    }

    // Deep Copy Constructor
    Employee(const Employee& other)
        : name(other.name), id(other.id), salary(other.salary) {
        cout << "Deep copy of " << other.name << " created." << endl;
        employeeCount++;
    }

    ~Employee() {
        cout << "Employee removed: " << name << endl;
        employeeCount--;
    }

    // Const function - cannot modify object
    void display() const {
        cout << "----------------------------------" << endl;
        cout << "Company Name : " << companyName << endl;
        cout << "Employee ID  : " << id << endl;
        cout << "Name         : " << name << endl;
        cout << "Salary       : $" << salary << endl;
        cout << "----------------------------------" << endl;
    }

    // Setters using this pointer (assignment requirement)
    void setName(const string& name) {
        this->name = name;  // this-> distinguishes member from parameter
    }

    void setSalary(double salary) {
        this->salary = salary;
    }

    // Getter for shallow copy demo
    string getName() const { return name; }

    // Non-static wrapper to show difference
    void showMyData() const {
        cout << "\n[Non-static member function call]\n";
        display();
    }

    // Static functions
    static void showTotalEmployees() {
        cout << "Total Employees in " << companyName << ": " << employeeCount << endl;
    }

    static void showEmployeeData(const Employee& emp) {
        cout << "\n[Static function - object passed by reference]\n";
        emp.display();
    }

    static Employee createTempEmployee() {
        Employee temp("Temp Worker", 999, 3000);
        cout << "Temporary employee created inside function.\n";
        return temp;
    }
};

// Initialize static members
int Employee::employeeCount = 0;
const string Employee::companyName = "TechSolutions";

int main() {
    cout << "===== TechSolutions Employee Management System =====\n\n";

    // 1. Dynamic allocation
    Employee* e1 = new Employee("Shazim", 37, 7000);
    Employee* e2 = new Employee("Atir", 42, 6500);

    e1->display();
    e2->display();

    // 2. Pass object to static function
    Employee::showEmployeeData(*e1);

    // 3. Return object from function
    Employee e4 = Employee::createTempEmployee();
    e4.display();

    // 4. Deep Copy Demo
    cout << "\n--- DEEP COPY DEMONSTRATION ---\n";
    Employee e3 = *e1;  // Deep copy
    e1->setName("Shazim adeel");
    e1->setSalary(9000);

    cout << "After modifying e1:\n";
    cout << "Original (e1): "; e1->display();
    cout << "Deep Copy (e3): "; e3.display();  // Unchanged

    // 5. SHALLOW COPY DANGER
    cout << "\n--- SHALLOW COPY DANGER ---\n";
    Employee* shallow = e1;  // Points to same object
    cout << "Before shallow hack:\n";
    e1->display();

    shallow->setName("HACKED!");
    cout << "After shallow hack (via pointer):\n";
    cout << "e1 is now: " << e1->getName() << endl;  // Changed!
    e1->display();

    // 6. Static vs Non-static
    e1->showMyData();
    Employee::showEmployeeData(*e1);

    // 7. Total employees
    Employee::showTotalEmployees();

    // Cleanup
    delete e1;
    delete e2;

    Employee::showTotalEmployees();

    cout << "\nProgram ended\n";
    return 0;
}
