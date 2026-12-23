#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

// Global variable
int studentCount = 0;

// Constant
const int SUBJECTS = 3;

// Function declaration
int add(int, int);

// Function with default argument
void welcome(string name = "Student") {
    cout << "Welcome, " << name << "!" << endl;
}

// Function overloading
int square(int n) {
    return n * n;
}

double square(double n) {
    return n * n;
}

// Call by reference
void swapNumbers(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Recursion
int factorial(int n) {
    if (n <= 1)
        return 1;

    return n * factorial(n - 1);
}

// Function template
template <typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// Structure
struct Address {
    string city;
    int pin;
};

// Base class
class Person {
protected:
    string name;
    int age;

public:
    // Parameterized constructor
    Person(string n, int a) {
        name = n;
        age = a;
    }

    // Virtual function
    virtual void display() const {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }

    // Virtual destructor
    virtual ~Person() {}
};

// Derived class
class Student : public Person {
private:
    int roll;
    int marks[SUBJECTS];

public:
    // Constructor
    Student(string n, int a, int r)
        : Person(n, a) {

        roll = r;

        for (int i = 0; i < SUBJECTS; i++) {
            marks[i] = 0;
        }

        studentCount++;
    }

    // Member function
    void inputMarks() {

        for (int i = 0; i < SUBJECTS; i++) {

            cout << "Enter marks for subject "
                 << i + 1 << ": ";

            cin >> marks[i];

            while (marks[i] < 0 || marks[i] > 100) {
                cout << "Invalid marks! Enter again: ";
                cin >> marks[i];
            }
        }
    }

    // Calculate total
    int totalMarks() const {

        int sum = 0;

        for (int i = 0; i < SUBJECTS; i++) {
            sum += marks[i];
        }

        return sum;
    }

    // Calculate percentage
    double percentage() const {
        return static_cast<double>(totalMarks()) / SUBJECTS;
    }

    // Conditional statements
    char grade() const {

        double p = percentage();

        if (p >= 90)
            return 'A';
        else if (p >= 80)
            return 'B';
        else if (p >= 70)
            return 'C';
        else if (p >= 60)
            return 'D';
        else if (p >= 40)
            return 'E';
        else
            return 'F';
    }

    // Function overriding
    void display() const override {

        cout << "\n===== STUDENT REPORT =====\n";

        Person::display();

        cout << "Roll Number: " << roll << endl;

        cout << "Marks: ";

        for (int i = 0; i < SUBJECTS; i++) {
            cout << marks[i] << " ";
        }

        cout << endl;

        cout << "Total: " << totalMarks() << endl;

        cout << fixed << setprecision(2);

        cout << "Percentage: "
             << percentage() << "%" << endl;

        cout << "Grade: " << grade() << endl;

        // Ternary operator
        cout << "Result: "
             << (percentage() >= 40 ? "PASS" : "FAIL")
             << endl;
    }

    // File handling
    void saveToFile() const {

        ofstream file("students.txt", ios::app);

        if (file.is_open()) {

            file << name << " "
                 << age << " "
                 << roll << " "
                 << percentage() << " "
                 << grade() << endl;

            file.close();

            cout << "Record saved successfully!\n";
        }
        else {
            cout << "Error opening file!\n";
        }
    }

    // Destructor
    ~Student() override {
        studentCount--;
    }
};

// Main function
int main() {

    // 1. Basic data types

    int number = 10;
    float decimal = 5.5f;
    double pi = 3.141592;
    char letter = 'A';
    bool isStudent = true;
    string college = "DDUC";

    cout << "===== BASIC DATA TYPES =====\n";

    cout << number << endl;
    cout << decimal << endl;
    cout << pi << endl;
    cout << letter << endl;
    cout << isStudent << endl;
    cout << college << endl;

    // 2. Arithmetic operators

    int a = 10, b = 3;

    cout << "\n===== OPERATORS =====\n";

    cout << "Addition: " << a + b << endl;
    cout << "Subtraction: " << a - b << endl;
    cout << "Multiplication: " << a * b << endl;
    cout << "Division: " << a / b << endl;
    cout << "Remainder: " << a % b << endl;

    // 3. Relational and logical operators

    cout << (a > b) << endl;
    cout << (a == b) << endl;
    cout << (a > 5 && b < 5) << endl;
    cout << (a > 20 || b < 5) << endl;

    // 4. If-else

    if (a % 2 == 0)
        cout << "Even Number\n";
    else
        cout << "Odd Number\n";

    // 5. For loop

    cout << "\nFor Loop: ";

    for (int i = 1; i <= 5; i++) {
        cout << i << " ";
    }

    // 6. While loop

    cout << "\nWhile Loop: ";

    int i = 1;

    while (i <= 5) {
        cout << i << " ";
        i++;
    }

    // 7. Do-while loop

    cout << "\nDo While Loop: ";

    int j = 1;

    do {
        cout << j << " ";
        j++;
    } while (j <= 5);

    // 8. One-dimensional array

    int arr[5] = {10, 20, 30, 40, 50};

    cout << "\nArray Elements: ";

    for (int k = 0; k < 5; k++) {
        cout << arr[k] << " ";
    }

    // 9. Two-dimensional array

    int matrix[2][2] = {
        {1, 2},
        {3, 4}
    };

    cout << "\nMatrix:\n";

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 2; c++) {
            cout << matrix[r][c] << " ";
        }

        cout << endl;
    }

    // 10. Strings

    string first = "Deep";
    string last = "Datta Chaudhury";

    string fullName = first + " " + last;

    cout << "\nFull Name: " << fullName << endl;
    cout << "Length: " << fullName.length() << endl;
    cout << "First Character: " << fullName[0] << endl;

    // 11. Functions

    welcome();
    welcome("Deep");

    cout << "Sum: " << add(10, 20) << endl;

    cout << "Square: " << square(5) << endl;
    cout << "Square: " << square(2.5) << endl;

    // 12. Call by reference

    int x = 10, y = 20;

    swapNumbers(x, y);

    cout << "After swapping: "
         << x << " " << y << endl;

    // 13. Recursion

    cout << "Factorial of 5: "
         << factorial(5) << endl;

    // 14. Pointers

    int value = 100;
    int *ptr = &value;

    cout << "\nValue: " << value << endl;
    cout << "Address: " << ptr << endl;
    cout << "Dereferenced Value: " << *ptr << endl;

    *ptr = 200;

    cout << "Modified Value: " << value << endl;

    // 15. Dynamic memory allocation

    int *dynamicNumber = new int(500);

    cout << "Dynamic Value: "
         << *dynamicNumber << endl;

    delete dynamicNumber;
    dynamicNumber = nullptr;

    // 16. Structure

    Address address;

    address.city = "Delhi";
    address.pin = 110001;

    cout << "City: " << address.city << endl;
    cout << "PIN: " << address.pin << endl;

    // 17. Vector (STL)

    vector<int> numbers = {10, 20, 30};

    numbers.push_back(40);
    numbers.push_back(50);

    cout << "Vector: ";

    for (int n : numbers) {
        cout << n << " ";
    }

    cout << "\nSize: " << numbers.size() << endl;

    // 18. Templates

    cout << "Maximum: "
         << maximum(10, 20) << endl;

    cout << "Maximum: "
         << maximum(5.5, 9.8) << endl;

    // 19. Exception handling

    try {
        int denominator = 0;

        if (denominator == 0)
            throw "Division by zero!";

        cout << 10 / denominator;
    }

    catch (const char* message) {
        cout << "Exception: " << message << endl;
    }

    // 20. Classes and objects

    Student s1("Deep Datta Chaudhury", 19, 101);

    // Runtime polymorphism
    Person *person = &s1;

    int choice;

    // 21. Menu-driven program

    do {

        cout << "\n===== STUDENT MANAGEMENT =====\n";
        cout << "1. Enter Marks\n";
        cout << "2. Display Report\n";
        cout << "3. Save Record\n";
        cout << "4. Student Count\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice))
            return 1;

        // Switch case
        switch (choice) {

            case 1:
                s1.inputMarks();
                break;

            case 2:
                person->display();
                break;

            case 3:
                s1.saveToFile();
                break;

            case 4:
                cout << "Students: "
                     << studentCount << endl;
                break;

            case 5:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}

// Function definition
int add(int a, int b) {
    return a + b;
}