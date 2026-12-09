
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <stack>
#include <queue>
#include <fstream>
#include <string>
#include <stdexcept>
#include <memory>
#include <limits>
#include <iomanip>

using namespace std;

// ========================================
// 1. FUNCTION TEMPLATES
// ========================================

template <typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// ========================================
// 2. RECURSION
// ========================================

long long factorial(int n) {
    if (n < 0 || n > 20)
        throw invalid_argument("Enter 0 to 20");

    if (n <= 1)
        return 1;

    return n * factorial(n - 1);
}

// ========================================
// 3. FUNCTION OVERLOADING
// ========================================

int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}

// ========================================
// 4. PASS BY REFERENCE
// ========================================

void swapValues(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// ========================================
// 5. STRING AND TWO POINTERS
// ========================================

bool isPalindrome(const string &s) {
    int left = 0;
    int right = static_cast<int>(s.size()) - 1;

    while (left < right) {
        if (s[left] != s[right])
            return false;

        left++;
        right--;
    }

    return true;
}

// ========================================
// 6. BINARY SEARCH - O(log n)
// ========================================

int binarySearch(const vector<int>& arr, int target) {
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
            return mid;

        else if (arr[mid] < target)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}

// ========================================
// 7. ABSTRACTION
// ========================================

class Person {
protected:
    string name;

public:
    Person(string n) : name(n) {}

    virtual void display() const = 0;

    virtual ~Person() {}
};

// ========================================
// 8. INHERITANCE AND ENCAPSULATION
// ========================================

class Student : public Person {
private:
    int roll;
    vector<int> marks;

public:

    // Constructor
    Student(string n, int r, vector<int> m)
        : Person(n), roll(r), marks(m) {

        if (name.empty())
            throw invalid_argument("Name cannot be empty");

        if (roll <= 0)
            throw invalid_argument("Invalid roll number");

        if (marks.empty())
            throw invalid_argument("No marks entered");

        for (int x : marks) {
            if (x < 0 || x > 100)
                throw invalid_argument("Invalid marks");
        }
    }

    // Getter
    int getRoll() const {
        return roll;
    }

    string getName() const {
        return name;
    }

    // Calculate average
    double average() const {
        int sum = 0;

        for (int x : marks)
            sum += x;

        return static_cast<double>(sum) / marks.size();
    }

    // Conditional statements
    char grade() const {
        double avg = average();

        if (avg >= 90)
            return 'A';

        else if (avg >= 75)
            return 'B';

        else if (avg >= 60)
            return 'C';

        else if (avg >= 40)
            return 'D';

        else
            return 'F';
    }

    // Runtime polymorphism
    void display() const override {
        cout << "\n------------------------";
        cout << "\nName: " << name;
        cout << "\nRoll: " << roll;

        cout << "\nMarks: ";

        for (int x : marks)
            cout << x << " ";

        cout << fixed << setprecision(2);
        cout << "\nAverage: " << average();
        cout << "\nGrade: " << grade();
        cout << "\n------------------------\n";
    }

    // Operator overloading
    bool operator<(const Student& other) const {
        return average() < other.average();
    }
};

// ========================================
// 9. STL - STANDARD TEMPLATE LIBRARY
// ========================================

void reviseSTL() {

    // VECTOR
    vector<int> v = {5, 2, 8, 2, 9, 1};

    cout << "\nOriginal vector: ";

    for (int x : v)
        cout << x << " ";

    sort(v.begin(), v.end());

    cout << "\nSorted vector: ";

    for (int x : v)
        cout << x << " ";

    // MAP - Frequency counting
    map<int, int> freq;

    for (int x : v)
        freq[x]++;

    cout << "\n\nFrequency:\n";

    // FIXED: Compatible with C++11 and C++14
    for (const auto& p : freq) {
        cout << p.first << " -> "
             << p.second << "\n";
    }

    // SET - Unique elements
    set<int> uniqueElements(v.begin(), v.end());

    cout << "\nUnique elements: ";

    for (int x : uniqueElements)
        cout << x << " ";

    // STACK - LIFO
    stack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    cout << "\nStack: ";

    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }

    // QUEUE - FIFO
    queue<int> q;

    q.push(10);
    q.push(20);
    q.push(30);

    cout << "\nQueue: ";

    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }

    // PRIORITY QUEUE - MAX HEAP
    priority_queue<int> pq;

    for (int x : v)
        pq.push(x);

    cout << "\nPriority queue: ";

    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }

    // STL ALGORITHMS
    cout << "\nMaximum element: "
         << *max_element(v.begin(), v.end());

    cout << "\nMinimum element: "
         << *min_element(v.begin(), v.end());

    cout << "\nCount of 2: "
         << count(v.begin(), v.end(), 2);

    cout << "\nBinary search for 8: "
         << binarySearch(v, 8);

    reverse(v.begin(), v.end());

    cout << "\nReversed vector: ";

    for (int x : v)
        cout << x << " ";

    cout << "\n";
}

// ========================================
// 10. POINTERS AND MEMORY MANAGEMENT
// ========================================

void revisePointers() {

    int x = 50;

    // Pointer
    int* ptr = &x;

    cout << "\nValue: " << x;
    cout << "\nAddress: " << ptr;
    cout << "\nDereference: " << *ptr;

    *ptr = 100;

    cout << "\nUpdated value: " << x;

    // Reference
    int &ref = x;

    ref = 200;

    cout << "\nReference updated value: " << x;

    // Dynamic memory allocation
    int* arr = new int[5];

    for (int i = 0; i < 5; i++)
        arr[i] = (i + 1) * 10;

    cout << "\nDynamic array: ";

    for (int i = 0; i < 5; i++)
        cout << arr[i] << " ";

    // Release memory
    delete[] arr;
    arr = nullptr;

    // Smart pointer - C++11 compatible
    unique_ptr<int> smart(new int(500));

    cout << "\nSmart pointer: "
         << *smart << "\n";
}

// ========================================
// 11. TWO DIMENSIONAL ARRAYS
// ========================================

void reviseMatrix() {

    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int diagonal = 0;
    int secondaryDiagonal = 0;

    cout << "\nMatrix:\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            cout << matrix[i][j] << " ";

            if (i == j)
                diagonal += matrix[i][j];

            if (i + j == 2)
                secondaryDiagonal += matrix[i][j];
        }

        cout << "\n";
    }

    cout << "\nPrimary diagonal sum: "
         << diagonal;

    cout << "\nSecondary diagonal sum: "
         << secondaryDiagonal;

    // Transpose
    cout << "\n\nTranspose:\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++)
            cout << matrix[j][i] << " ";

        cout << "\n";
    }

    // Rotate 90 degrees clockwise
    cout << "\n90 degree rotation:\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 2; j >= 0; j--)
            cout << matrix[j][i] << " ";

        cout << "\n";
    }
}

// ========================================
// 12. FILE HANDLING
// ========================================

void saveStudents(const vector<Student>& students) {

    ofstream file("students.txt");

    if (!file)
        throw runtime_error("Cannot open file");

    file << fixed << setprecision(2);

    for (const auto& s : students) {

        file << s.getRoll() << " "
             << s.getName() << " "
             << s.average() << " "
             << s.grade() << "\n";
    }

    file.close();

    if (!file)
        throw runtime_error("Failed to save file");

    cout << "\nData saved successfully.\n";
}

void readFile() {

    ifstream file("students.txt");

    if (!file) {
        cout << "\nFile not found.\n";
        return;
    }

    string line;

    cout << "\nSaved student records:\n";

    while (getline(file, line))
        cout << line << "\n";

    file.close();
}

// ========================================
// 13. INPUT VALIDATION
// ========================================

int readInt() {

    int value;

    if (!(cin >> value))
        throw runtime_error("Enter a valid integer");

    return value;
}

// ========================================
// 14. SORTING ALGORITHMS
// ========================================

void bubbleSort(vector<int>& arr) {

    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++) {

        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j] > arr[j + 1]) {

                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

void selectionSort(vector<int>& arr) {

    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++) {

        int minIndex = i;

        for (int j = i + 1; j < n; j++) {

            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        swap(arr[i], arr[minIndex]);
    }
}

void insertionSort(vector<int>& arr) {

    int n = static_cast<int>(arr.size());

    for (int i = 1; i < n; i++) {

        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {

            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void printVector(const vector<int>& arr) {

    for (int x : arr)
        cout << x << " ";

    cout << "\n";
}

void reviseSorting() {

    vector<int> original = {64, 25, 12, 22, 11};

    vector<int> a = original;
    vector<int> b = original;
    vector<int> c = original;

    cout << "\nOriginal: ";
    printVector(original);

    bubbleSort(a);
    selectionSort(b);
    insertionSort(c);

    cout << "Bubble sort: ";
    printVector(a);

    cout << "Selection sort: ";
    printVector(b);

    cout << "Insertion sort: ";
    printVector(c);
}

// ========================================
// 15. BITWISE OPERATORS
// ========================================

void reviseBitwise() {

    int a = 5;
    int b = 3;

    cout << "\na = " << a;
    cout << "\nb = " << b;

    cout << "\nAND: " << (a & b);
    cout << "\nOR: " << (a | b);
    cout << "\nXOR: " << (a ^ b);
    cout << "\nNOT: " << (~a);
    cout << "\nLeft shift: " << (a << 1);
    cout << "\nRight shift: " << (a >> 1);

    if (a & 1)
        cout << "\n" << a << " is odd.\n";
    else
        cout << "\n" << a << " is even.\n";
}

// ========================================
// 16. MAIN FUNCTION
// ========================================

int main() {

    vector<Student> students;

    int choice = -1;

    do {

        cout << "\n====================================";
        cout << "\n       C++ MEGA REVISION SYSTEM";
        cout << "\n====================================\n";

        cout << "1. Add student\n";
        cout << "2. Display students\n";
        cout << "3. Sort by performance\n";
        cout << "4. Search student\n";
        cout << "5. Revise STL\n";
        cout << "6. Revise pointers\n";
        cout << "7. Revise matrices\n";
        cout << "8. Save to file\n";
        cout << "9. Read file\n";
        cout << "10. Functions and recursion\n";
        cout << "11. Sorting algorithms\n";
        cout << "12. Bitwise operators\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";

        if (!(cin >> choice)) {

            if (cin.eof())
                break;

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid input. Try again.\n";
            continue;
        }

        try {

            switch (choice) {

                case 1: {

                    string name;
                    int roll;
                    vector<int> marks(3);

                    cout << "Enter name: ";
                    getline(cin >> ws, name);

                    cout << "Enter roll: ";
                    roll = readInt();

                    // Check duplicate roll number
                    for (const auto& s : students) {

                        if (s.getRoll() == roll)
                            throw invalid_argument(
                                "Roll number already exists"
                            );
                    }

                    cout << "Enter 3 subject marks: ";

                    for (int &x : marks)
                        x = readInt();

                    students.emplace_back(
                        name, roll, marks
                    );

                    cout << "Student added successfully!\n";

                    break;
                }

                case 2: {

                    if (students.empty())
                        cout << "No students available.\n";

                    for (const auto& s : students) {

                        const Person& person = s;

                        person.display();
                    }

                    break;
                }

                case 3: {

                    // Lambda function
                    sort(
                        students.begin(),
                        students.end(),

                        [](const Student& a,
                           const Student& b) {

                            return a.average() > b.average();
                        }
                    );

                    if (students.empty())
                        cout << "No students available.\n";

                    for (const auto& s : students)
                        s.display();

                    break;
                }

                case 4: {

                    cout << "Enter roll: ";

                    int target = readInt();

                    bool found = false;

                    // Linear search
                    for (const auto& s : students) {

                        if (s.getRoll() == target) {

                            s.display();

                            found = true;

                            break;
                        }
                    }

                    if (!found)
                        cout << "Student not found.\n";

                    break;
                }

                case 5:

                    reviseSTL();

                    break;

                case 6:

                    revisePointers();

                    break;

                case 7:

                    reviseMatrix();

                    break;

                case 8:

                    saveStudents(students);

                    break;

                case 9:

                    readFile();

                    break;

                case 10: {

                    cout << "\nFactorial of 5: "
                         << factorial(5);

                    cout << "\nMaximum integer: "
                         << maximum(10, 20);

                    cout << "\nMaximum double: "
                         << maximum(5.5, 7.8);

                    cout << "\nInteger addition: "
                         << add(5, 7);

                    cout << "\nDouble addition: "
                         << add(5.5, 7.2);

                    int a = 10;
                    int b = 20;

                    swapValues(a, b);

                    cout << "\nAfter swap: "
                         << a << " " << b;

                    cout << "\nIs madam palindrome? "
                         << boolalpha
                         << isPalindrome("madam");

                    cout << "\n";

                    break;
                }

                case 11:

                    reviseSorting();

                    break;

                case 12:

                    reviseBitwise();

                    break;

                case 0:

                    cout << "\nRevision completed!\n";
                    cout << "Keep coding and improving.\n";

                    break;

                default:

                    cout << "Invalid choice.\n";
            }
        }

        catch (const exception& e) {

            cout << "\nError: " << e.what() << "\n";

            if (cin.eof())
                break;

            if (cin.fail()) {

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
            }
        }

    } while (choice != 0);

    return 0;
}
