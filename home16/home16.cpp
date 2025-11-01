// home16.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
using namespace std;

class Fraction {
private:
    int numerator;
    int denominator;

    int gcd(int a, int b) const {
        if (b == 0) return a;
        return gcd(b, a % b);
    }

    void simplify() {
        if (denominator == 0) {
            cout << "Знаменник не може бути нулем" << endl;
            return;
        }

        int a = (numerator < 0) ? -numerator : numerator;
        int b = (denominator < 0) ? -denominator : denominator;
        int divisor = gcd(a, b);

        numerator /= divisor;
        denominator /= divisor;

        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction() : numerator(0), denominator(1) {}

    Fraction(int num, int den) : numerator(num), denominator(den) {
        if (den == 0) {
            cout << "Знаменник не може бути нулем" << endl;
            denominator = 1;
        }
        simplify();
    }

    Fraction(int num) : numerator(num), denominator(1) {}

    void input() {
        cout << "Чисельник: ";
        cin >> numerator;

        do {
            cout << "Знаменник (не нуль): ";
            cin >> denominator;
            if (denominator == 0) {
                cout << "Знаменник не може бути нулем" << endl;
            }
        } while (denominator == 0);

        simplify();
    }

    void setNumerator(int num) {
        numerator = num;
        simplify();
    }

    void setDenominator(int den) {
        if (den == 0) {
            cout << "Знаменник не може бути нулем" << endl;
            return;
        }
        denominator = den;
        simplify();
    }

    int getNumerator() const { return numerator; }
    int getDenominator() const { return denominator; }

    Fraction operator+(const Fraction& other) const {
        int newNumerator = numerator * other.denominator + other.numerator * denominator;
        int newDenominator = denominator * other.denominator;
        return Fraction(newNumerator, newDenominator);
    }

    Fraction operator-(const Fraction& other) const {
        int newNumerator = numerator * other.denominator - other.numerator * denominator;
        int newDenominator = denominator * other.denominator;
        return Fraction(newNumerator, newDenominator);
    }

    Fraction operator*(const Fraction& other) const {
        int newNumerator = numerator * other.numerator;
        int newDenominator = denominator * other.denominator;
        return Fraction(newNumerator, newDenominator);
    }

    Fraction operator/(const Fraction& other) const {
        if (other.numerator == 0) {
            cout << "Неможна ділити на нуль" << endl;
            return Fraction(0, 1);
        }
        int newNumerator = numerator * other.denominator;
        int newDenominator = denominator * other.numerator;
        return Fraction(newNumerator, newDenominator);
    }

    Fraction operator-() const {
        return Fraction(-numerator, denominator);
    }

    bool operator==(const Fraction& other) const {
        return numerator == other.numerator && denominator == other.denominator;
    }

    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    bool operator<(const Fraction& other) const {
        return numerator * other.denominator < other.numerator * denominator;
    }

    bool operator>(const Fraction& other) const {
        return numerator * other.denominator > other.numerator * denominator;
    }

    bool operator<=(const Fraction& other) const {
        return !(*this > other);
    }

    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }

    double toDecimal() const {
        return static_cast<double>(numerator) / denominator;
    }

    void print() const {
        if (denominator == 1) {
            cout << numerator;
        }
        else {
            cout << numerator << "/" << denominator;
        }
    }

    void printMixed() const {
        if (denominator == 0) {
            cout << "Невизначений";
            return;
        }

        int whole = numerator / denominator;
        int remainder = numerator % denominator;

        if (remainder < 0) remainder = -remainder;

        if (whole == 0) {
            print();
        }
        else if (remainder == 0) {
            cout << whole;
        }
        else {
            cout << whole << " " << remainder << "/" << denominator;
        }
    }
};

// Демонстрація роботи класу
int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);


    Fraction f1(1, 2);
    Fraction f2(3, 4);
    Fraction f3;

    cout << "Дріб 1: ";
    f1.print();
    cout << endl;

    cout << "Дріб 2: ";
    f2.print();
    cout << endl;

    cout << "\nВведіть дріб 3:"<<endl;
    f3.input();
    cout << "Дріб 3: ";
    f3.print();
    cout <<"\n\n";


    Fraction sum = f1 + f2;
    cout << "f1 + f2 = ";
    sum.print();
    cout << " = " << sum.toDecimal() << endl;

    Fraction diff = f1 - f2;
    cout << "f1 - f2 = ";
    diff.print();
    cout << " = " << diff.toDecimal() << endl;

    Fraction product = f1 * f2;
    cout << "f1 * f2 = ";
    product.print();
    cout << " = " << product.toDecimal() << endl;

    Fraction quotient = f1 / f2;
    cout << "f1 / f2 = ";
    quotient.print();
    cout << " = " << quotient.toDecimal() << endl;


    cout << "\nf1 == f2: " << (f1 == f2 ? "так" : "ні") << endl;
    cout << "f1 != f2: " << (f1 != f2 ? "так" : "ні") << endl;
    cout << "f1 < f2: " << (f1 < f2 ? "так" : "ні") << endl;
    cout << "f1 > f2: " << (f1 > f2 ? "так\n" : "ні\n") << endl;


    Fraction f4(-2, 3);
    Fraction f5(1, 4);

    cout << "Дріб 4: ";
    f4.print();
    cout << endl;

    cout << "Дріб 5: ";
    f5.print();
    cout << endl;

    Fraction negSum = f4 + f5;
    cout << "f4 + f5 = ";
    negSum.print();
    cout << "\n\n";


    Fraction f6(7, 3);
    Fraction f7(-5, 2);

    cout << "Дріб 6: ";
    f6.print();
    cout << " як змішане число: ";
    f6.printMixed();
    cout << endl;

    cout << "Дріб 7: ";
    f7.print();
    cout << " як змішане число: ";
    f7.printMixed();
    cout << endl;

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
