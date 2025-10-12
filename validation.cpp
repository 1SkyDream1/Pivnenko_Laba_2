#include <iostream>
#include <limits>
#include "validation.h"

using namespace std;

int getValidInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка ввода. Введите целое число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

float getValidFloat(const string& prompt) {
    float value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка ввода. Введите число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

float getValidPositiveFloat(const string& prompt) {
    float value;
    while (true) {
        value = getValidFloat(prompt);
        if (value > 0) {
            return value;
        }
        cout << "Ошибка! Значение должно быть положительным. Попробуйте снова: ";
    }
}

int getValidPositiveInt(const string& prompt) {
    int value;
    while (true) {
        value = getValidInt(prompt);
        if (value > 0) {
            return value;
        }
        cout << "Ошибка! Значение должно быть положительным. Попробуйте снова: ";
    }
}

bool getYesNoInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt << " (y/n): ";
        getline(cin, input);
        if (input == "y" || input == "Y") {
            return true;
        }
        else if (input == "n" || input == "N") {
            return false;
        }
        cout << "Ошибка! Введите 'y' или 'n': ";
    }
}

int getValidId(const string& prompt) {
    int value;
    while (true) {
        value = getValidInt(prompt);
        if (value > 0) {
            return value;
        }
        cout << "Ошибка! ID должен быть положительным числом. Попробуйте снова: ";
    }
}