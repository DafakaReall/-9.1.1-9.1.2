#include <iostream>
#include <string>
#include <cstring>

using namespace std;

union CarNumber {
    int digitNumber;    // П'ятизначний номер (наприклад, 12345)
    char wordNumber[9]; // Слово до 8 символів + '\0'
};

struct Car {
    string color;
    string model;
    CarNumber number;
    bool isWordNumber = false;
};

// Заповнення одного екземпляра структури Car
void fillCar(Car& car) {
    cout << "Колір: ";
    cin >> car.color;

    cout << "Модель: ";
    cin >> car.model;

    int typeChoice;
    cout << "Тип номера (1 - п'ятизначний номер, 2 - слово до 8 символів): ";
    cin >> typeChoice;

    if (typeChoice == 2) {
        string temp;
        cout << "Введіть слово (до 8 символів): ";
        cin >> temp;
        if (temp.size() > 8) {
            temp = temp.substr(0, 8);
        }
        car.isWordNumber = true;
        memset(car.number.wordNumber, 0, sizeof(car.number.wordNumber));
        for (size_t i = 0; i < temp.size(); ++i) {
            car.number.wordNumber[i] = temp[i];
        }
        car.number.wordNumber[temp.size()] = '\0';
    }
    else {
        car.isWordNumber = false;
        cout << "Введіть п'ятизначний номер: ";
        cin >> car.number.digitNumber;
    }
}

// Друк одного екземпляра структури Car
void printCar(const Car& car, int index = -1) {
    if (index >= 0) {
        cout << "[" << index + 1 << "] ";
    }
    cout << "Модель: " << car.model
        << " | Колір: " << car.color
        << " | Номер: ";
    if (car.isWordNumber) {
        cout << car.number.wordNumber << " (слово)";
    }
    else {
        cout << car.number.digitNumber << " (число)";
    }
    cout << "\n";
}

// Редагування машини в масиві
void editCar(Car cars[], int size) {
    int idx;
    cout << "Введіть номер машини у списку для редагування (1.." << size << "): ";
    cin >> idx;

    if (idx < 1 || idx > size) {
        cout << "Невірний індекс.\n";
        return;
    }

    cout << "Введіть нові дані для машини #" << idx << ":\n";
    fillCar(cars[idx - 1]);
    cout << "Дані оновлено.\n";
}

// Друк усіх машин у масиві
void printAllCars(const Car cars[], int size) {
    cout << "\n=== Список усіх машин ===\n";
    for (int i = 0; i < size; ++i) {
        printCar(cars[i], i);
    }
}

// Пошук машини за номером (і за числом, і за словом)
void searchCarByNumber(const Car cars[], int size) {
    int searchType;
    cout << "Шукати за номером: 1 - числовим, 2 - словом: ";
    cin >> searchType;

    bool found = false;
    if (searchType == 2) {
        string query;
        cout << "Введіть слово для пошуку: ";
        cin >> query;

        for (int i = 0; i < size; ++i) {
            if (cars[i].isWordNumber && query == cars[i].number.wordNumber) {
                printCar(cars[i], i);
                found = true;
            }
        }
    }
    else {
        int queryNum;
        cout << "Введіть числовий номер для пошуку: ";
        cin >> queryNum;

        for (int i = 0; i < size; ++i) {
            if (!cars[i].isWordNumber && cars[i].number.digitNumber == queryNum) {
                printCar(cars[i], i);
                found = true;
            }
        }
    }

    if (!found) {
        cout << "Машину з таким номером не знайдено.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    // 1. Окремий екземпляр структури Car та його функції
    Car singleCar;
    cout << "=== Заповнення окремої машини ===\n";
    fillCar(singleCar);
    cout << "=== Друк окремої машини ===\n";
    printCar(singleCar);

    // 2. Масив із 10 екземплярів структури Car
    const int CAR_COUNT = 10;
    Car cars[CAR_COUNT] = {
        {"Чорний", "Toyota", {.digitNumber = 10245}, false},
        {"Білий", "BMW", {.wordNumber = "TURBO8"}, true},
        {"Сірий", "Audi", {.digitNumber = 54321}, false},
        {"Синій", "Ford", {.digitNumber = 22110}, false},
        {"Червоний", "Mazda", {.wordNumber = "ZOOM"}, true},
        {"Зелений", "Skoda", {.digitNumber = 77889}, false},
        {"Срібний", "Honda", {.digitNumber = 33445}, false},
        {"Жовтий", "VW", {.wordNumber = "TAXI01"}, true},
        {"Коричневий", "Volvo", {.digitNumber = 90123}, false},
        {"Білий", "Kia", {.digitNumber = 65432}, false}
    };

    int choice;
    do {
        cout << "\n=== МЕНЮ (Машини) ===\n";
        cout << "1. Редагувати машину\n";
        cout << "2. Друк усіх машин\n";
        cout << "3. Пошук машини за номером\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            editCar(cars, CAR_COUNT);
            break;
        case 2:
            printAllCars(cars, CAR_COUNT);
            break;
        case 3:
            searchCarByNumber(cars, CAR_COUNT);
            break;
        case 0:
            cout << "Вихід із програми.\n";
            break;
        default:
            cout << "Невірний пункт меню.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}