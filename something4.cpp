/*
   OBJECT ORIENTED PROGRAMMING LAB (DSL-504)
   Combined source file containing Programs 1-14 (C++) and Programs 15-16 (Java reference).

   The C++ programs are kept as separate selectable sections because each original
   program has its own main() function.

   Compile any C++ program using:
       g++ -std=c++17 OOP_lab_all_programs.cpp -DPROGRAM=1 -o oop_program
       ./oop_program

   Change PROGRAM to a number from 1 to 14.

   Programs 15 and 16 are Java programs. They are preserved as comments at the
   end of this file and must be copied into a .java file to compile with javac.
*/

#ifndef PROGRAM
#define PROGRAM 1
#endif

#if PROGRAM == 1

// PROGRAM 1: Date Class
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
using namespace std;

class Date {
private:
    int date, month, year;

    bool isLeapYear(int y) const {
        return (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
    }

    int daysInMonth(int m, int y) const {
        int days[] = {31, 28, 31, 30, 31, 30,
                      31, 31, 30, 31, 30, 31};

        if (m == 2 && isLeapYear(y))
            return 29;

        return days[m - 1];
    }

    bool isValid(int d, int m, int y) const {
        if (y <= 0 || m < 1 || m > 12)
            return false;

        return d >= 1 && d <= daysInMonth(m, y);
    }

public:
    Date(int d, int m, int y) {
        if (!isValid(d, m, y))
            throw invalid_argument("Invalid date");

        date = d;
        month = m;
        year = y;
    }

    void setDate(int d) {
        if (isValid(d, month, year))
            date = d;
        else
            throw invalid_argument("Invalid date");
    }

    void setMonth(int m) {
        if (isValid(date, m, year))
            month = m;
        else
            throw invalid_argument("Invalid month");
    }

    void setYear(int y) {
        if (isValid(date, month, y))
            year = y;
        else
            throw invalid_argument("Invalid year");
    }

    void printDate() const {
        string months[] = {
            "January", "February", "March", "April",
            "May", "June", "July", "August",
            "September", "October", "November", "December"
        };

        cout << months[month - 1] << " "
             << setw(2) << setfill('0') << date
             << ", " << year << endl;
    }

    bool isSame(const Date &d) const {
        return date == d.date &&
               month == d.month &&
               year == d.year;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;
    try {
        Date d1(15, 8, 2024);
        Date d2(15, 8, 2024);

        d1.printDate();
        d2.printDate();

        if (d1.isSame(d2))
            cout << "Both dates are same." << endl;
        else
            cout << "Dates are different." << endl;

        d2.setDate(20);
        d2.printDate();
    }
    catch (const invalid_argument &e) {
        cout << e.what() << endl;
    }

    return 0;
}

#elif PROGRAM == 2

// PROGRAM 2: Arithmetic Operations Using Inline Functions
#include <iostream>
using namespace std;

inline int add(int a, int b) {
    return a + b;
}

inline int subtract(int a, int b) {
    return a - b;
}

inline int multiply(int a, int b) {
    return a * b;
}

inline double divide(int a, int b) {
    return (double)a / b;
}

inline int modulus(int a, int b) {
    return a % b;
}

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;
    int a, b;

    cout << "Enter two numbers: ";
    cin >> a >> b;

    cout << "Addition: " << add(a, b) << endl;
    cout << "Subtraction: " << subtract(a, b) << endl;
    cout << "Multiplication: " << multiply(a, b) << endl;

    if (b != 0) {
        cout << "Division: " << divide(a, b) << endl;
        cout << "Modulus: " << ::modulus(a, b) << endl;
    }
    else {
        cout << "Division and modulus by zero are not possible." << endl;
    }

    return 0;
}

#elif PROGRAM == 3

// PROGRAM 3: Bank Account
#include <iostream>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    double balance;

public:
    BankAccount(int acc, double bal) {
        accountNumber = acc;
        balance = bal;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully." << endl;
        }
        else {
            cout << "Invalid deposit amount." << endl;
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount." << endl;
        }
        else if (amount > balance) {
            cout << "Insufficient balance." << endl;
        }
        else {
            balance -= amount;
            cout << "Amount withdrawn successfully." << endl;
        }
    }

    double getBalance() {
        return balance;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    BankAccount account(101, 5000);

    account.deposit(2000);
    account.withdraw(1500);

    cout << "Current Balance: " << account.getBalance() << endl;

    return 0;
}

#elif PROGRAM == 4

// PROGRAM 4: TIME Class and Addition of Two Time Objects
#include <iostream>
#include <iomanip>
using namespace std;

class TIME {
private:
    int hours, minutes, seconds;

public:
    TIME(int h = 0, int m = 0, int s = 0) {
        hours = h;
        minutes = m;
        seconds = s;
    }

    void display() {
        cout << setfill('0')
             << setw(2) << hours << ":"
             << setw(2) << minutes << ":"
             << setw(2) << seconds << endl;
    }

    TIME add(TIME t1, TIME t2) {
        TIME result;

        result.seconds = t1.seconds + t2.seconds;
        result.minutes = t1.minutes + t2.minutes;
        result.hours = t1.hours + t2.hours;

        result.minutes += result.seconds / 60;
        result.seconds %= 60;

        result.hours += result.minutes / 60;
        result.minutes %= 60;

        return result;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    TIME t1(11, 50, 45);
    TIME t2(2, 20, 30);
    TIME t3;

    cout << "First Time: ";
    t1.display();

    cout << "Second Time: ";
    t2.display();

    t3 = t3.add(t1, t2);

    cout << "Sum of Times: ";
    t3.display();

    return 0;
}

#elif PROGRAM == 5

// PROGRAM 5: Counting Objects Created and Destroyed
#include <iostream>
using namespace std;

class Counter {
private:
    static int created;
    static int destroyed;

public:
    Counter() {
        created++;
    }

    ~Counter() {
        destroyed++;
    }

    static void showCount() {
        cout << "Objects Created: " << created << endl;
        cout << "Objects Destroyed: " << destroyed << endl;
        cout << "Objects Alive: " << created - destroyed << endl;
        cout << endl;
    }
};

int Counter::created = 0;
int Counter::destroyed = 0;

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    cout << "First Block:" << endl;
    {
        Counter c1, c2;
        Counter::showCount();

        cout << "Second Block:" << endl;
        {
            Counter c3, c4;
            Counter::showCount();
        }

        cout << "After Second Block:" << endl;
        Counter::showCount();
    }

    cout << "After First Block:" << endl;
    Counter::showCount();

    cout << "Third Block:" << endl;
    {
        Counter c5;
        Counter::showCount();
    }

    cout << "Final Count:" << endl;
    Counter::showCount();

    return 0;
}

#elif PROGRAM == 6

// PROGRAM 6: Operator Overloading for Strings
#include <iostream>
#include <string>
using namespace std;

class String {
private:
    string str;

public:
    String(string s = "") {
        str = s;
    }

    String operator+(const String &s) {
        return String(str + s.str);
    }

    bool operator==(const String &s) {
        return str == s.str;
    }

    char& operator[](int index) {
        return str.at(index);
    }

    String& operator=(const String &s) {
        if (this != &s)
            str = s.str;

        return *this;
    }

    void display() {
        cout << str << endl;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    string a, b;

    cout << "Enter first string: ";
    getline(cin, a);

    cout << "Enter second string: ";
    getline(cin, b);

    String s1(a), s2(b), s3;

    s3 = s1 + s2;

    cout << "\nConcatenated String: ";
    s3.display();

    if (s1 == s2)
        cout << "Both strings are equal." << endl;
    else
        cout << "Strings are not equal." << endl;

    cout << "First character of first string: " << s1[0] << endl;

    s3 = s1;

    cout << "Copied String: ";
    s3.display();

    return 0;
}

#elif PROGRAM == 7

// PROGRAM 7: Matrix Operations Using Operator Overloading
#include <iostream>
using namespace std;

class Matrix {
private:
    int a[10][10];
    int r, c;

public:
    Matrix(int row = 0, int col = 0) {
        r = row;
        c = col;
    }

    void input() {
        cout << "Enter matrix elements:\n";
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                cin >> a[i][j];
            }
        }
    }

    void display() {
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                cout << a[i][j] << " ";
            }
            cout << endl;
        }
    }

    Matrix operator+(Matrix m) {
        Matrix result(r, c);

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                result.a[i][j] = a[i][j] + m.a[i][j];
            }
        }

        return result;
    }

    Matrix operator-(Matrix m) {
        Matrix result(r, c);

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                result.a[i][j] = a[i][j] - m.a[i][j];
            }
        }

        return result;
    }

    Matrix operator*(Matrix m) {
        if (c != m.r) {
            cout << "Matrix multiplication is not possible.\n";
            return Matrix();
        }

        Matrix result(r, m.c);

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < m.c; j++) {
                result.a[i][j] = 0;

                for (int k = 0; k < c; k++) {
                    result.a[i][j] += a[i][k] * m.a[k][j];
                }
            }
        }

        return result;
    }

    bool valid() {
        return r > 0 && c > 0;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    int m, n, choice;

    cout << "Enter number of rows and columns: ";
    cin >> m >> n;

    if (m <= 0 || n <= 0 || m > 10 || n > 10) {
        cout << "Invalid matrix size.";
        return 0;
    }

    Matrix A(m, n), B(m, n), C;

    cout << "Enter first matrix:\n";
    A.input();

    cout << "Enter second matrix:\n";
    B.input();

    do {
        cout << "\n1. Addition";
        cout << "\n2. Subtraction";
        cout << "\n3. Multiplication";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                C = A + B;
                cout << "Addition:\n";
                C.display();
                break;

            case 2:
                C = A - B;
                cout << "Subtraction:\n";
                C.display();
                break;

            case 3:
                C = A * B;
                if (C.valid()) {
                    cout << "Multiplication:\n";
                    C.display();
                }
                break;

            case 4:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid choice!";
        }
    } while (choice != 4);

    return 0;
}

#elif PROGRAM == 8

// PROGRAM 8: Overloading Stream Insertion and Extraction Operators
#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    int rollNo;
    string name;

public:
    friend istream& operator>>(istream &in, Student &s) {
        cout << "Enter roll number: ";
        in >> s.rollNo;

        cout << "Enter name: ";
        in >> ws;
        getline(in, s.name);

        return in;
    }

    friend ostream& operator<<(ostream &out, const Student &s) {
        out << "Roll Number: " << s.rollNo << endl;
        out << "Name: " << s.name << endl;

        return out;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No. 24BCD062" << endl;
    Student s;

    cin >> s;

    cout << "\nStudent Details:\n";
    cout << s;

    return 0;
}

#elif PROGRAM == 9

// PROGRAM 9: Virtual Function
#include <iostream>
using namespace std;

class Base {
public:
    virtual void display() {
        cout << "Display function of Base class." << endl;
    }
};

class Derived : public Base {
public:
    void display() override {
        cout << "Display function of Derived class." << endl;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No:. 24BCD062" << endl;

    Base *ptr;
    Base b;
    Derived d;
    ptr = &b;
    ptr->display();
    ptr = &d;
    ptr->display();
    return 0;
}

#elif PROGRAM == 10

// PROGRAM 10: Virtual Base Class
#include <iostream>
using namespace std;

class A {
public:
    int x;
    void getData() {
        cout << "Enter a number: ";
        cin >> x;
    }

    void display() {
        cout << "Value of x: " << x << endl;
    }
};

class B : virtual public A {
};

class C : virtual public A {
};

class D : public B, public C {
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;

    D obj;
    obj.getData();
    obj.display();

    return 0;
}

#elif PROGRAM == 11

// PROGRAM 11: Runtime Polymorphism to Display Area of Shapes
#include <iostream>
using namespace std;

class Shaped {
public:
    virtual void display_area() {
        cout << "Area of shape" << endl;
    }
};

class Triangle : public Shaped {
private:
    float base, height;

public:
    Triangle(float b, float h) {
        base = b;
        height = h;
    }

    void display_area() override {
        cout << "Area of Triangle: " << 0.5 * base * height << endl;
    }
};

class Rectangle : public Shaped {
private:
    float length, breadth;

public:
    Rectangle(float l, float b) {
        length = l;
        breadth = b;
    }

    void display_area() override {
        cout << "Area of Rectangle: " << length * breadth << endl;
    }
};

class Circle : public Shaped {
private:
    float radius;

public:
    Circle(float r) {
        radius = r;
    }

    void display_area() override {
        cout << "Area of Circle: " << 3.14 * radius * radius << endl;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No:. 24BCD062" << endl;
    Triangle t(10, 5);
    Rectangle r(10, 6);
    Circle c(7);

    Shaped *ptr;

    ptr = &t;
    ptr->display_area();

    ptr = &r;
    ptr->display_area();

    ptr = &c;
    ptr->display_area();

    return 0;
}

#elif PROGRAM == 12

// PROGRAM 12: Abstract Vehicle Class
#include <iostream>
using namespace std;

class Vehicle {
public:
    virtual void start() = 0;
    virtual void stop() = 0;
};

class Car : public Vehicle {
public:
    void start() override {
        cout << "Car is starting." << endl;
    }

    void stop() override {
        cout << "Car is stopping." << endl;
    }
};

class Bike : public Vehicle {
public:
    void start() override {
        cout << "Bike is starting." << endl;
    }

    void stop() override {
        cout << "Bike is stopping." << endl;
    }
};

class Bus : public Vehicle {
public:
    void start() override {
        cout << "Bus is starting." << endl;
    }

    void stop() override {
        cout << "Bus is stopping." << endl;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No:. 24BCD062" << endl;

    Car c;
    Bike b;
    Bus bus;

    Vehicle *ptr;

    ptr = &c;
    ptr->start();
    ptr->stop();

    ptr = &b;
    ptr->start();
    ptr->stop();

    ptr = &bus;
    ptr->start();
    ptr->stop();

    return 0;
}

#elif PROGRAM == 13

// PROGRAM 13: Abstract Shape Class and Area Function
#include <iostream>
using namespace std;

class Shape {
public:
    virtual double area() = 0;
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) {
        radius = r;
    }

    double area() override {
        return 3.14 * radius * radius;
    }
};

class Rectangle : public Shape {
private:
    double length, breadth;

public:
    Rectangle(double l, double b) {
        length = l;
        breadth = b;
    }

    double area() override {
        return length * breadth;
    }
};

class Triangle : public Shape {
private:
    double base, height;

public:
    Triangle(double b, double h) {
        base = b;
        height = h;
    }

    double area() override {
        return 0.5 * base * height;
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No:. 24BCD062" << endl;
    Circle c(7);
    Rectangle r(10, 5);
    Triangle t(8, 6);
    Shape *ptr;
    ptr = &c;
    cout << "Area of Circle: " << ptr->area() << endl;

    ptr = &r;
    cout << "Area of Rectangle: " << ptr->area() << endl;

    ptr = &t;
    cout << "Area of Triangle: " << ptr->area() << endl;

    return 0;
}

#elif PROGRAM == 14

// PROGRAM 14: Composition Using Address and Person Classes
#include <iostream>
#include <string>
using namespace std;

class Address {
private:
    string street, city, zipCode;

public:
    void setAddress(string s, string c, string z) {
        street = s;
        city = c;
        zipCode = z;
    }

    void displayAddress() {
        cout << "Street: " << street << endl;
        cout << "City: " << city << endl;
        cout << "Zip Code: " << zipCode << endl;
    }
};

class Person {
private:
    string name;
    int age;
    Address address;

public:
    void setPerson(string n, int a, string s, string c, string z) {
        name = n;
        age = a;
        address.setAddress(s, c, z);
    }

    void displayPerson() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Address Details:" << endl;
        address.displayAddress();
    }
};

int main() {
    cout << "Name: Nasir Yousuf" << endl;
    cout << "Roll No.: 24BCD062" << endl;
    Person p1, p2;

    p1.setPerson("Nasir", 20, "Jamia Nagar", "New Delhi", "110025");
    p2.setPerson("Rahul", 21, "Lajpat Nagar", "New Delhi", "110024");

    cout << "Person 1 Details:" << endl;
    p1.displayPerson();

    cout << "\nPerson 2 Details:" << endl;
    p2.displayPerson();

    return 0;
}

#else
#error "Select PROGRAM from 1 to 14. Programs 15 and 16 are Java, not C++."
#endif

/*
===============================================================================
PROGRAM 15: Runtime Polymorphism in Java Using Abstract Class
Save separately as Main.java to compile.
===============================================================================

abstract class Shape {
    abstract void display();
}

class Circle extends Shape {
    void display() {
        System.out.println("This is a Circle.");
    }
}

class Rectangle extends Shape {
    void display() {
        System.out.println("This is a Rectangle.");
    }
}

class Triangle extends Shape {
    void display() {
        System.out.println("This is a Triangle.");
    }
}

public class Main {
    public static void main(String[] args) {
        System.out.println("Name: Nasir Yousuf ");
        System.out.println("Roll No.: 24BCD062");
        Shape s;

        s = new Circle();
        s.display();

        s = new Rectangle();
        s.display();

        s = new Triangle();
        s.display();
    }
}

===============================================================================
PROGRAM 16: Runtime Polymorphism in Java Using Interface
Save separately as Main.java to compile.
===============================================================================

interface Shape {
    void display();
}

class Circle implements Shape {
    public void display() {
        System.out.println("This is a Circle.");
    }
}

class Rectangle implements Shape {
    public void display() {
        System.out.println("This is a Rectangle.");
    }
}

class Triangle implements Shape {
    public void display() {
        System.out.println("This is a Triangle.");
    }
}

public class Main {
    public static void main(String[] args) {
        System.out.println("Name: Nasir Yousuf");
        System.out.println("Roll No.: 24BCD062");
        Shape s;

        s = new Circle();
        s.display();

        s = new Rectangle();
        s.display();

        s = new Triangle();
        s.display();
    }
}
*/
