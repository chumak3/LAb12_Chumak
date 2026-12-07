#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

void clearScreen() {
    cout << "\033[2J\033[H";
}

void pauseMs(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}

void printCenteredColored(const string& text, int yOffset, const string& ansiStyle) {
    int consoleWidth = 80;
    int consoleHeight = 24;

    int x = (consoleWidth - static_cast<int>(text.length())) / 2;
    if (x < 1) x = 1;
    int y = (consoleHeight / 2) + yOffset;
    if (y < 1) y = 1;

    cout << "\033[" << y << ";" << x << "H" << ansiStyle << text << "\033[0m" << flush;
}

void task1_SquareOfMinMaxSum(const int* a, const int* b, const int* c, const int* d) {
    int minVal = min({*a, *b, *c, *d});
    int maxVal = max({*a, *b, *c, *d});
    long long result = static_cast<long long>(pow(minVal + maxVal, 2));

    clearScreen();
    string msg = "Квадрат суми min (" + to_string(minVal) + ") та max (" + to_string(maxVal) + ") = " + to_string(result);

    printCenteredColored(msg, 0, "\033[1;33;44m");
    printCenteredColored("Натисніть Enter для повернення в меню...", 2, "\033[0;37m");
    cin.ignore();
    cin.get();
}

void task2_DiffOfSquareSums(const int* a, const int* b, const int* c, const int* d) {
    long long sumSq13 = static_cast<long long>(pow(*a, 2) + pow(*c, 2));
    long long sumSq24 = static_cast<long long>(pow(*b, 2) + pow(*d, 2));
    long long result = sumSq13 - sumSq24;

    clearScreen();
    string msg = "(" + to_string(*a) + "^2 + " + to_string(*c) + "^2) - (" + to_string(*b) + "^2 + " + to_string(*d) + "^2) = " + to_string(result);

    printCenteredColored(msg, 0, "\033[1;37;42m");
    printCenteredColored("Натисніть Enter для повернення в меню...", 2, "\033[0;37m");
    cin.ignore();
    cin.get();
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    int a, b, c, d;
    int choice;

    while (true) {
        clearScreen();
        cout << "1 - Перша задача\n";
        cout << "2 - Друга задача\n";
        cout << "0 - Вихід\n";
        cout << "Вибір: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice != 1 && choice != 2) {
            cout << "Невірний вибір.\n";
            pauseMs(1000);
            continue;
        }

        cout << "Введіть чотири натуральних числа: ";
        cin >> a >> b >> c >> d;

        if (a <= 0 || b <= 0 || c <= 0 || d <= 0) {
            cout << "Числа мають бути натуральними.\n";
            pauseMs(1500);
            continue;
        }

        if (choice == 1) {
            task1_SquareOfMinMaxSum(&a, &b, &c, &d);
        } else if (choice == 2) {
            task2_DiffOfSquareSums(&a, &b, &c, &d);
        }
    }

    return 0;
}
