#include <iostream>
#include <string>
#include <cmath>

using namespace std;

enum EntityType {
    Bird = 1,
    Livestock = 2,
    Human = 3
};

union Characteristic {
    double flightSpeed;     // Для птаха — швидкість польоту (дійсне число)
    bool isClovenHoofed;    // Для худоби — парнокопитна (логічна змінна)
    int iq;                 // Для людини — рівень IQ (ціла змінна)
};

struct LivingBeing {
    double moveSpeed;
    EntityType type;
    string color;
    Characteristic trait;
};

string typeToString(EntityType type) {
    switch (type) {
    case Bird: return "Птах";
    case Livestock: return "Худоба";
    case Human: return "Людина";
    default: return "Невідомо";
    }
}

// Введення інформації про один екземпляр
void inputEntity(LivingBeing& entity) {
    cout << "Швидкість пересування: ";
    cin >> entity.moveSpeed;

    int t;
    cout << "Тип (1 - Птах, 2 - Худоба, 3 - Людина): ";
    cin >> t;
    if (t == 1) entity.type = Bird;
    else if (t == 2) entity.type = Livestock;
    else entity.type = Human;

    cout << "Колір: ";
    cin >> entity.color;

    if (entity.type == Bird) {
        cout << "Швидкість польоту (дійсне число): ";
        cin >> entity.trait.flightSpeed;
    }
    else if (entity.type == Livestock) {
        int hoof;
        cout << "Парнокопитна (1 - так, 0 - ні): ";
        cin >> hoof;
        entity.trait.isClovenHoofed = (hoof != 0);
    }
    else {
        cout << "Рівень IQ (ціле число): ";
        cin >> entity.trait.iq;
    }
}

// Друк інформації про один екземпляр
void printEntity(const LivingBeing& entity, int index = -1) {
    if (index >= 0) {
        cout << "[" << index + 1 << "] ";
    }
    cout << "Тип: " << typeToString(entity.type)
        << " | Колір: " << entity.color
        << " | Швидкість пересування: " << entity.moveSpeed
        << " | Характеристика: ";

    if (entity.type == Bird) {
        cout << "швидкість польоту = " << entity.trait.flightSpeed;
    }
    else if (entity.type == Livestock) {
        cout << "парнокопитна = " << (entity.trait.isClovenHoofed ? "так" : "ні");
    }
    else {
        cout << "IQ = " << entity.trait.iq;
    }
    cout << "\n";
}

// Редагування запису в масиві
void editEntity(LivingBeing entities[], int size) {
    int idx;
    cout << "Введіть номер запису для редагування (1.." << size << "): ";
    cin >> idx;

    if (idx < 1 || idx > size) {
        cout << "Невірний номер запису.\n";
        return;
    }

    cout << "Введіть нові дані для запису #" << idx << ":\n";
    inputEntity(entities[idx - 1]);
    cout << "Запис оновлено.\n";
}

// Друк усього списку
void printAllEntities(const LivingBeing entities[], int size) {
    cout << "\n=== Усі живі сутності ===\n";
    for (int i = 0; i < size; ++i) {
        printEntity(entities[i], i);
    }
}

// Пошук за характеристикою
void searchByCharacteristic(const LivingBeing entities[], int size) {
    int filterType;
    cout << "Оберіть характеристику для пошуку:\n";
    cout << "1 - Птах (за швидкістю польоту)\n";
    cout << "2 - Худоба (парнокопитна: так/ні)\n";
    cout << "3 - Людина (за рівнем IQ)\n";
    cout << "Вибір: ";
    cin >> filterType;

    bool found = false;

    if (filterType == 1) {
        double targetSpeed;
        cout << "Введіть швидкість польоту: ";
        cin >> targetSpeed;

        for (int i = 0; i < size; ++i) {
            if (entities[i].type == Bird && fabs(entities[i].trait.flightSpeed - targetSpeed) < 1e-6) {
                printEntity(entities[i], i);
                found = true;
            }
        }
    }
    else if (filterType == 2) {
        int hoofInput;
        cout << "Шукати парнокопитних? (1 - так, 0 - ні): ";
        cin >> hoofInput;
        bool targetHoof = (hoofInput != 0);

        for (int i = 0; i < size; ++i) {
            if (entities[i].type == Livestock && entities[i].trait.isClovenHoofed == targetHoof) {
                printEntity(entities[i], i);
                found = true;
            }
        }
    }
    else if (filterType == 3) {
        int targetIq;
        cout << "Введіть рівень IQ: ";
        cin >> targetIq;

        for (int i = 0; i < size; ++i) {
            if (entities[i].type == Human && entities[i].trait.iq == targetIq) {
                printEntity(entities[i], i);
                found = true;
            }
        }
    }
    else {
        cout << "Невірний вибір.\n";
        return;
    }

    if (!found) {
        cout << "Записів за вказаною характеристикою не знайдено.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    // 1. Окремий екземпляр структури
    LivingBeing singleEntity;
    cout << "=== Введення окремої живої сутності ===\n";
    inputEntity(singleEntity);
    cout << "=== Друк окремої живої сутності ===\n";
    printEntity(singleEntity);

    // 2. Масив із 10 екземплярів
    const int ENTITY_COUNT = 10;
    LivingBeing entities[ENTITY_COUNT] = {
        {12.5, Bird, "Білий", {.flightSpeed = 45.0}},
        {5.0, Livestock, "Коричневий", {.isClovenHoofed = true}},
        {6.2, Human, "Світлий", {.iq = 120}},
        {8.0, Bird, "Сірий", {.flightSpeed = 30.5}},
        {4.5, Livestock, "Чорний", {.isClovenHoofed = true}},
        {5.8, Human, "Смаглявий", {.iq = 135}},
        {15.0, Bird, "Чорний", {.flightSpeed = 60.0}},
        {3.5, Livestock, "Білий", {.isClovenHoofed = false}},
        {6.0, Human, "Світлий", {.iq = 105}},
        {10.0, Bird, "Коричневий", {.flightSpeed = 30.5}}
    };

    int choice;
    do {
        cout << "\n=== МЕНЮ (Живі сутності) ===\n";
        cout << "1. Редагувати дані\n";
        cout << "2. Друк усього списку\n";
        cout << "3. Пошук за характеристикою\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            editEntity(entities, ENTITY_COUNT);
            break;
        case 2:
            printAllEntities(entities, ENTITY_COUNT);
            break;
        case 3:
            searchByCharacteristic(entities, ENTITY_COUNT);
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