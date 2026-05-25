#define _CRT_SECURE_NO_WARNINGS // Отключает ошибку безопасности strncpy в Visual Studio
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstring>

using namespace std;

// Структура для хранения данных об автомобиле
struct Car {
    char carBrand[50];
    char color[50];
    char plateNumber[20];
    int year;
    char owner[50];
};

// Функция для удаления лишних пробелов по краям строки
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// 1. Создание базы данных из текстового файла
vector<Car> loadFromTextFile(const string& filename) {
    vector<Car> db;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия текстового файла: " << filename << endl;
        cout << "Убедитесь, что файл лежит в папке с проектом!" << endl;
        return db;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string brand, color, plate, yearStr, owner;

        if (getline(ss, brand, '/') && getline(ss, color, '/') &&
            getline(ss, plate, '/') && getline(ss, yearStr, '/') &&
            getline(ss, owner)) {

            Car car;
            // Безопасно копируем строки в char-массивы структуры
            strncpy(car.carBrand, trim(brand).c_str(), sizeof(car.carBrand) - 1);
            car.carBrand[sizeof(car.carBrand) - 1] = '\0';

            strncpy(car.color, trim(color).c_str(), sizeof(car.color) - 1);
            car.color[sizeof(car.color) - 1] = '\0';

            strncpy(car.plateNumber, trim(plate).c_str(), sizeof(car.plateNumber) - 1);
            car.plateNumber[sizeof(car.plateNumber) - 1] = '\0';

            car.year = stoi(trim(yearStr));

            strncpy(car.owner, trim(owner).c_str(), sizeof(car.owner) - 1);
            car.owner[sizeof(car.owner) - 1] = '\0';

            db.push_back(car);
        }
    }
    file.close();
    cout << "База данных успешно загружена из текста. Записей: " << db.size() << endl;
    return db;
}

// 2. Запись базы данных в бинарный файл
void saveToBinaryFile(const string& filename, const vector<Car>& db) {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "Ошибка создания бинарного файла!" << endl;
        return;
    }
    for (const auto& car : db) {
        file.write(reinterpret_cast<const char*>(&car), sizeof(Car));
    }
    file.close();
    cout << "Данные успешно сохранены в бинарный файл: " << filename << endl;
}

// 4. Просмотр базы данных (объявлена раньше для вызова в добавлении)
void printDatabase(const vector<Car>& db) {
    if (db.empty()) {
        cout << "База данных пуста!" << endl;
        return;
    }
    cout << "\n-----------------------------------------------------------------------------------------\n";
    cout << "Марка\t\t| Цвет\t\t| Номер\t\t| Год\t| Владелец\n";
    cout << "-----------------------------------------------------------------------------------------\n";
    for (const auto& car : db) {
        cout << car.carBrand << "\t\t| "
            << car.color << "\t\t| "
            << car.plateNumber << "\t\t| "
            << car.year << "\t| "
            << car.owner << "\n";
    }
    cout << "-----------------------------------------------------------------------------------------\n";
}

// 3. Добавление одиночной записи с клавиатуры
void addCarFromKeyboard(vector<Car>& db, const string& binFilename) {
    Car car;
    string buffer;

    cout << "Введите марку машины: ";
    cin >> ws; getline(cin, buffer);
    strncpy(car.carBrand, buffer.c_str(), sizeof(car.carBrand) - 1);
    car.carBrand[sizeof(car.carBrand) - 1] = '\0';

    cout << "Введите цвет: ";
    getline(cin, buffer);
    strncpy(car.color, buffer.c_str(), sizeof(car.color) - 1);
    car.color[sizeof(car.color) - 1] = '\0';

    cout << "Введите госномер: ";
    getline(cin, buffer);
    strncpy(car.plateNumber, buffer.c_str(), sizeof(car.plateNumber) - 1);
    car.plateNumber[sizeof(car.plateNumber) - 1] = '\0';

    cout << "Введите год выпуска: ";
    cin >> car.year;

    cout << "Введите владельца: ";
    cin >> ws; getline(cin, buffer);
    strncpy(car.owner, buffer.c_str(), sizeof(car.owner) - 1);
    car.owner[sizeof(car.owner) - 1] = '\0';

    // Добавляем в оперативную память
    db.push_back(car);

    // Дописываем в бинарный файл на диске
    ofstream file(binFilename, ios::binary | ios::app);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&car), sizeof(Car));
        file.close();
        cout << "Запись успешно добавлена в базу и бинарный файл." << endl;
    }
    else {
        cout << "Ошибка записи в бинарный файл!" << endl;
    }
}

// Вспомогательная функция сохранения результатов поиска в текст
void saveSearchResults(const string& filename, const vector<Car>& results) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка создания файла результатов: " << filename << endl;
        return;
    }
    for (const auto& car : results) {
        file << car.carBrand << " / " << car.color << " / "
            << car.plateNumber << " / " << car.year << " / " << car.owner << "\n";
    }
    file.close();
    cout << "Результаты сохранены в файл: " << filename << " (Найдено: " << results.size() << ")" << endl;
}

// 5. Поиск по 3-м условиям
void executeQueries(const vector<Car>& db) {
    vector<Car> query1, query2, query3;

    for (const auto& car : db) {
        string brand(car.carBrand);
        string color(car.color);
        string owner(car.owner);

        // Условие 1: 2018 год И (Black ИЛИ White)
        if (car.year == 2018 && (color == "Black" || color == "White")) {
            query1.push_back(car);
        }
        // Условие 2: (Toyota ИЛИ Nissan) И (Ivanov ИЛИ Volkov)
        if ((brand == "Toyota" || brand == "Nissan") && (owner == "Ivanov" || owner == "Volkov")) {
            query2.push_back(car);
        }
        // Условие 3: Год < 2016 И цвет Red
        if (car.year < 2016 && color == "Red") {
            query3.push_back(car);
        }
    }

    cout << "\n=== ВЫПОЛНЕНИЕ ПОИСКОВЫХ ЗАПРОСОВ ===\n";

    cout << "\nЗапрос 1 (2018 год, черный или белый цвет):\n";
    printDatabase(query1);
    saveSearchResults("query1_results.txt", query1);

    cout << "\nЗапрос 2 (Toyota или Nissan с владельцем Ivanov или Volkov):\n";
    printDatabase(query2);
    saveSearchResults("query2_results.txt", query2);

    cout << "\nЗапрос 3 (Год < 2016 и красный цвет):\n";
    printDatabase(query3);
    saveSearchResults("query3_results.txt", query3);
}

int main() {
    setlocale(LC_ALL, "Russian");

    // ВАЖНО: Замените Surname на вашу фамилию
    const string txtInput = "Zhdanov_input_structure.txt";
    const string binFile = "Zhdanov_database.bin";

    vector<Car> database;
    int choice;

    do {
        cout << "\n===== ГЛАВНОЕ МЕНЮ =====\n";
        cout << "1. Создать БД из текстового файла\n";
        cout << "2. Записать БД в бинарный файл\n";
        cout << "3. Добавить запись с клавиатуры\n";
        cout << "4. Просмотреть текущую базу данных\n";
        cout << "5. Выполнить поиск по 3-м условиям и сохранить\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            cout << "Некорректный ввод! Завершение работы." << endl;
            break;
        }

        switch (choice) {
        case 1:
            database = loadFromTextFile(txtInput);
            break;
        case 2:
            if (database.empty()) {
                cout << "Сначала загрузите базу данных (Пункт 1)!" << endl;
            }
            else {
                saveToBinaryFile(binFile, database);
            }
            break;
        case 3:
            addCarFromKeyboard(database, binFile);
            break;
        case 4:
            printDatabase(database);
            break;
        case 5:
            if (database.empty()) {
                cout << "База данных пуста для проведения поиска!" << endl;
            }
            else {
                executeQueries(database);
            }
            break;
        case 0:
            cout << "Программа завершена." << endl;
            break;
        default:
            cout << "Неверный пункт меню! Попробуйте снова." << endl;
        }
    } while (choice != 0);

    return 0;
}
