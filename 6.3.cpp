#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

struct Date {
    int day;
    int month;
    int year;
};

struct Product {
    string name;
    double price;
    Date productionDate;
    Date expirationDate;
    int quantity;
    string manufacturer;
};

bool isLeapYear(int);
bool isValidDate(int, int, int);
long long dateToDays(const Date&);
bool isExpired(const Product&, const Date&);
void printDate(const Date&);
void printHeader();
void printProduct(const Product&);
void resize(Product*&, int&);
Product inputProduct();
Date inputToday();
void readFromFile(Product*&, int&, int&);

int main() {
    int capacity = 10;
    int count = 0;
    Product* products = new Product[capacity];

    readFromFile(products, count, capacity);
    Date today = inputToday();

    int choice;
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        cout << "1. Показать весь список товаров\n";
        cout << "2. Добавить новую запись товара\n";
        cout << "3. Сформировать отчет (просрочка)\n";
        cout << "0. Завершить работу\n";
        cout << "Выберите пункт: ";

        if (!(cin >> choice)) {
            cin.clear();
            string dummy;
            getline(cin, dummy);
            choice = -1;
        }

        switch (choice) {
            case 1:
                if (count == 0) {
                    cout << "\n[!] Список товаров пуст.\n";
                } else {
                    cout << "\nПОЛНЫЙ СПИСОК ТОВАРОВ:\n";
                    printHeader();
                    for (int i = 0; i < count; ++i) {
                        printProduct(products[i]);
                    }
                    cout << string(110, '-') << endl;
                }
                break;

            case 2:
                if (count == capacity) {
                    resize(products, capacity);
                }
                products[count++] = inputProduct();
                cout << "\n[+] Запись успешно добавлена в базу.\n";
                break;

            case 3: {
                bool found = false;
                double totalValue = 0;
                cout << "\nОТЧЕТ ПО ПРОСРОЧЕННЫМ ТОВАРАМ (Текущая дата: ";
                printDate(today);
                cout << ")\n";
                printHeader();
                for (int i = 0; i < count; ++i) {
                    if (isExpired(products[i], today)) {
                        printProduct(products[i]);
                        totalValue += products[i].price * products[i].quantity;
                        found = true;
                    }
                }
                if (!found) {
                    cout << "| " << setw(106) << left << "Просроченных товаров в базе не обнаружено." << " |" << endl;
                }
                cout << string(110, '-') << endl;
                if (found) {
                    cout << "ОБЩАЯ СУММА УБЫТКОВ (ПРОСРОЧКА): " << fixed << setprecision(2) << totalValue << " сом\n";
                }
                break;
            }

            case 0:
                cout << "Программа завершена.\n";
                break;

            default:
                cout << "Ошибка: Неверный выбор пункта меню.\n";
                break;
        }
    } while (choice != 0);

    delete[] products;
    return 0;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool isValidDate(int d, int m, int y) {
    if (y < 0 || m < 1 || m > 12 || d < 1) return false;
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (isLeapYear(y)) daysInMonth[2] = 29;
    return d <= daysInMonth[m];
}

long long dateToDays(const Date& d) {
    return (long long)d.year * 365 + d.month * 30 + d.day;
}

bool isExpired(const Product& p, const Date& today) {
    return dateToDays(p.expirationDate) < dateToDays(today);
}

void printDate(const Date& d) {
    cout << setfill('0')
         << setw(2) << d.day << '.'
         << setw(2) << d.month << '.'
         << setw(4) << d.year
         << setfill(' ');
}
void printHeader() {
    cout << left
         << setw(18) << "Название"

         << right
         << setw(15) << "Цена"
         << setw(15) << "Кол-во"
         << setw(15) << "Сумма"

         << setw(20) << "Изготов."
         << setw(20) << "Годен до"

         << setw(30) << "Производитель"

         << right
         << setw(14) << "Итого"
         << endl;

    cout << string(120, '-') << endl;
}
void printProduct(const Product& p) {
    double total;

    total = p.price * p.quantity;

    cout << left
         << setw(18) << p.name;

    cout << right
         << fixed << setprecision(2)
         << setw(12) << p.price
         << setw(10) << p.quantity
         << setw(14) << total;

    cout << "   ";
    printDate(p.productionDate);

    cout << "   ";
    printDate(p.expirationDate);

    cout << left
         << setw(22) << ("   " + p.manufacturer);

    cout << right
         << setw(11) << total
         << endl;
}

void resize(Product*& products, int& capacity) {
    int newCapacity = capacity * 2;
    Product* newProducts = new Product[newCapacity];
    for (int i = 0; i < capacity; ++i) {
        newProducts[i] = products[i];
    }
    delete[] products;
    products = newProducts;
    capacity = newCapacity;
}

Product inputProduct() {
    Product p;
    cout << "Наименование товара: ";
    cin >> p.name;
    cout << "Цена за единицу: ";
    cin >> p.price;
    cout << "Количество: ";
    cin >> p.quantity;
    
    while (true) {
        cout << "Дата изготовления (ДД ММ ГГГГ): ";
        cin >> p.productionDate.day >> p.productionDate.month >> p.productionDate.year;
        if (isValidDate(p.productionDate.day, p.productionDate.month, p.productionDate.year)) break;
        cout << "Ошибка: некорректная дата.\n";
    }

    while (true) {
        cout << "Срок годности до (ДД ММ ГГГГ): ";
        cin >> p.expirationDate.day >> p.expirationDate.month >> p.expirationDate.year;
        if (isValidDate(p.expirationDate.day, p.expirationDate.month, p.expirationDate.year)) break;
        cout << "Ошибка: некорректная дата.\n";
    }

    cout << "Производитель: ";
    cin >> p.manufacturer;
    return p;
}

Date inputToday() {
    Date d;
    while (true) {
        cout << "Введите сегодняшнюю дату (ДД ММ ГГГГ): ";
        if (cin >> d.day >> d.month >> d.year && isValidDate(d.day, d.month, d.year)) break;
        cout << "Ошибка: некорректная дата.\n";
        cin.clear();
        string dummy;
        getline(cin, dummy);
    }
    return d;
}

void readFromFile(Product*& products, int& count, int& capacity) {
    string filename;
    cout << "Введите имя файла для чтения данных: ";
    cin >> filename;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "[!] Файл '" << filename << "' не найден. Работа с пустым списком.\n";
        return;
    }
    while (true) {
        if (count == capacity) resize(products, capacity);
        if (!(file >> products[count].name 
                   >> products[count].price 
                   >> products[count].productionDate.day 
                   >> products[count].productionDate.month 
                   >> products[count].productionDate.year 
                   >> products[count].expirationDate.day 
                   >> products[count].expirationDate.month 
                   >> products[count].expirationDate.year 
                   >> products[count].quantity 
                   >> products[count].manufacturer)) break;
        count++;
    }
    file.close();
}
