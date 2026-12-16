#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <map>
#include <set>
#include <stack>
#include <queue>
#include <stdexcept>

using namespace std;

// 1. FUNCTIONS
int add(int a, int b) {
    return a + b;
}

// 2. FUNCTION OVERLOADING
double add(double a, double b) {
    return a + b;
}

// 3. PASS BY REFERENCE
void swapValues(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// 4. RECURSION
int factorial(int n) {
    if (n <= 1)
        return 1;

    return n * factorial(n - 1);
}

// 5. FUNCTION TEMPLATE
template <typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// 6. STRUCTURE
struct Address {
    string city;
    int pin;
};

// 7. CLASS AND OBJECT
class Student {
private:
    int marks; // Encapsulation

public:
    string name;
    static int count;

    // Default constructor
    Student() {
        name = "Unknown";
        marks = 0;
        count++;
    }

    // Parameterized constructor
    Student(string n, int m) {
        name = n;
        marks = m;
        count++;
    }

    // Copy constructor
    Student(const Student &s) {
        name = s.name;
        marks = s.marks;
        count++;
    }

    // Setter
    void setMarks(int m) {
        if (m >= 0 && m <= 100)
            marks = m;
    }

    // Getter
    int getMarks() const {
        return marks;
    }

    // Virtual function
    virtual void display() const {
        cout << name << ": " << marks << endl;
    }

    // Destructor
    virtual ~Student() {
        count--;
    }
};

int Student::count = 0;

// 8. INHERITANCE
class CollegeStudent : public Student {
public:
    string college;

    CollegeStudent(string n, int m, string c)
        : Student(n, m) {
        college = c;
    }

    // Runtime polymorphism
    void display() const override {
        cout << name << " | "
             << getMarks() << " | "
             << college << endl;
    }
};

// 9. ABSTRACTION
class Shape {
public:
    virtual double area() const = 0;
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
private:
    double length, width;

public:
    Rectangle(double l, double w) {
        length = l;
        width = w;
    }

    double area() const override {
        return length * width;
    }
};

// 10. OPERATOR OVERLOADING
class Complex {
public:
    int real, imaginary;

    Complex(int r, int i) {
        real = r;
        imaginary = i;
    }

    Complex operator+(const Complex &c) const {
        return Complex(
            real + c.real,
            imaginary + c.imaginary
        );
    }

    void display() const {
        cout << real << " + "
             << imaginary << "i" << endl;
    }
};

int main() {

    // 11. VARIABLES AND DATA TYPES
    int age = 18;
    float percentage = 83.5f;
    double pi = 3.14159265;
    char grade = 'A';
    bool passed = true;
    string name = "Deep";
    const int MAX_MARKS = 100;

    cout << "\n--- DATA TYPES ---\n";

    cout << name << endl;
    cout << age << endl;
    cout << percentage << endl;
    cout << pi << endl;
    cout << grade << endl;
    cout << boolalpha << passed << endl;
    cout << MAX_MARKS << endl;

    // 12. INPUT AND OUTPUT
    int number;

    cout << "\nEnter a number: ";
    cin >> number;

    // 13. OPERATORS
    int a = 10, b = 3;

    cout << "\n--- OPERATORS ---\n";

    cout << a + b << endl;
    cout << a - b << endl;
    cout << a * b << endl;
    cout << a / b << endl;
    cout << a % b << endl;

    cout << (a > b) << endl;
    cout << (a == b) << endl;
    cout << (a > 0 && b > 0) << endl;

    // Bitwise operators
    cout << (a & b) << endl;
    cout << (a | b) << endl;
    cout << (a ^ b) << endl;
    cout << (a << 1) << endl;
    cout << (a >> 1) << endl;

    // 14. CONDITIONAL STATEMENTS
    if (number > 0)
        cout << "Positive\n";
    else if (number < 0)
        cout << "Negative\n";
    else
        cout << "Zero\n";

    // Ternary operator
    cout << (number % 2 == 0 ? "Even" : "Odd");

    // 15. SWITCH CASE
    switch (grade) {
        case 'A':
            cout << "\nExcellent\n";
            break;

        case 'B':
            cout << "\nGood\n";
            break;

        default:
            cout << "\nKeep improving\n";
    }

    // 16. LOOPS
    cout << "\n--- LOOPS ---\n";

    for (int i = 1; i <= 5; i++)
        cout << i << " ";

    int i = 1;

    while (i <= 5) {
        cout << i << " ";
        i++;
    }

    i = 1;

    do {
        cout << i << " ";
        i++;
    } while (i <= 5);

    // Break and continue
    for (int j = 1; j <= 10; j++) {
        if (j == 3)
            continue;

        if (j == 8)
            break;

        cout << j << " ";
    }

    // 17. ONE-DIMENSIONAL ARRAY
    int arr[5] = {10, 20, 30, 40, 50};

    cout << "\n--- ARRAY ---\n";

    for (int x : arr)
        cout << x << " ";

    // 18. TWO-DIMENSIONAL ARRAY
    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    cout << "\n--- MATRIX ---\n";

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            cout << matrix[r][c] << " ";
        }
        cout << endl;
    }

    // 19. STRINGS
    string text = "Hello World";

    cout << "\n--- STRINGS ---\n";

    cout << text.length() << endl;
    cout << text.substr(0, 5) << endl;
    cout << text.find("World") << endl;

    text.append(" C++");

    cout << text << endl;

    reverse(text.begin(), text.end());

    cout << text << endl;

    // 20. POINTERS AND REFERENCES
    int value = 100;
    int *ptr = &value;
    int &ref = value;

    cout << "\n--- POINTERS ---\n";

    cout << value << endl;
    cout << &value << endl;
    cout << ptr << endl;
    cout << *ptr << endl;

    *ptr = 200;
    ref = 300;

    cout << value << endl;

    // 21. DYNAMIC MEMORY ALLOCATION
    int *dynamicNumber = new int(500);

    cout << *dynamicNumber << endl;

    delete dynamicNumber;
    dynamicNumber = nullptr;

    int *dynamicArray = new int[3]{1, 2, 3};

    delete[] dynamicArray;
    dynamicArray = nullptr;

    // 22. FUNCTION CALLS
    cout << "\n--- FUNCTIONS ---\n";

    cout << add(10, 20) << endl;
    cout << add(2.5, 3.5) << endl;
    cout << factorial(5) << endl;
    cout << maximum(10, 20) << endl;

    swapValues(a, b);

    cout << a << " " << b << endl;

    // 23. STRUCTURE
    Address address = {"Siliguri", 734001};

    cout << address.city << endl;

    // 24. OBJECT-ORIENTED PROGRAMMING
    cout << "\n--- OOP ---\n";

    Student s1;
    Student s2("Deep", 95);
    Student s3(s2);

    s1.setMarks(90);

    s1.display();
    s2.display();
    s3.display();

    cout << Student::count << endl;

    // Inheritance
    CollegeStudent cs(
        "Deep", 95, "IIT Guwahati"
    );

    cs.display();

    // Runtime polymorphism
    Student *studentPtr = &cs;

    studentPtr->display();

    // Abstraction
    Rectangle rectangle(10, 5);

    Shape *shape = &rectangle;

    cout << shape->area() << endl;

    // Operator overloading
    Complex c1(2, 3);
    Complex c2(4, 5);

    Complex c3 = c1 + c2;

    c3.display();

    // 25. STL VECTOR
    cout << "\n--- VECTOR ---\n";

    vector<int> v = {5, 2, 8, 1, 3};

    v.push_back(10);
    v.pop_back();

    sort(v.begin(), v.end());

    for (int x : v)
        cout << x << " ";

    cout << "\nSize: " << v.size() << endl;

    // 26. STL MAP
    map<string, int> marks;

    marks["Python"] = 95;
    marks["C++"] = 90;
    marks["Electronics"] = 85;

    for (const auto &p : marks) {
        cout << p.first << ": "
             << p.second << endl;
    }

    // 27. STL SET
    set<int> uniqueNumbers = {1, 2, 2, 3, 3};

    for (int x : uniqueNumbers)
        cout << x << " ";

    // 28. STACK (LIFO)
    stack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    cout << "\nStack top: " << st.top();

    st.pop();

    // 29. QUEUE (FIFO)
    queue<int> q;

    q.push(10);
    q.push(20);
    q.push(30);

    cout << "\nQueue front: " << q.front();

    q.pop();

    // 30. EXCEPTION HANDLING
    cout << "\n--- EXCEPTIONS ---\n";

    try {
        int numerator = 10;
        int denominator = 0;

        if (denominator == 0)
            throw runtime_error("Division by zero");

        cout << numerator / denominator;
    }
    catch (const exception &e) {
        cout << e.what() << endl;
    }

    // 31. FILE HANDLING
    ofstream outFile("student.txt");

    if (outFile.is_open()) {
        outFile << "Learning C++ Programming\n";
        outFile << "Object Oriented Programming\n";
        outFile.close();
    }

    ifstream inFile("student.txt");

    string line;

    while (getline(inFile, line)) {
        cout << line << endl;
    }

    inFile.close();

    // 32. LAMBDA FUNCTION
    auto square = [](int x) {
        return x * x;
    };

    cout << square(5) << endl;

    // 33. STL SEARCHING
    if (binary_search(v.begin(), v.end(), 5))
        cout << "Element found\n";

    // 34. TYPE CASTING
    int x = 5;
    int y = 2;

    cout << static_cast<double>(x) / y << endl;

    return 0;
}