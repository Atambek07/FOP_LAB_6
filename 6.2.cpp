#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Date {
    int day;
    int month;
    int year;
};

bool isLeapYear(int);
bool isValidDate(int, int, int);
int compareDate(const Date&, const Date&);
bool isDateInRange(const Date&, const Date&, const Date&);
void formatDate(const Date&);
int seasonCode(const Date&);
Date inputDate(const string&);
void resize(Date*&, int&);
void showSeasons(const Date*, int);
Date generateRandomDate(const Date&, const Date&);

int main() {
    srand(time(0));
    int randomCount, capacity, count;

    cout << "Введите количество  дат для генерации: ";
    while (!(cin >> randomCount) || randomCount < 0) {
        cout << "Ошибка: введите положительное число: ";
        cin.clear();
        string dummy;
        getline(cin, dummy);
    }

    Date startDate = inputDate("Введите начало диапазона");
    Date endDate = inputDate("Введите конец диапазона");

    if (compareDate(startDate, endDate) > 0) {
        Date temp = startDate;
        startDate = endDate;
        endDate = temp;
    }


    capacity = (randomCount > 10) ? randomCount + 10 : 10;
    count = 0;
    Date* dates = new Date[capacity];

    for (int i = 0; i < randomCount; ++i) {
        dates[count++] = generateRandomDate(startDate, endDate);
    }

    if (randomCount > 0) {
        cout << "Сгенерировано " << randomCount << " случайных дат.\n";
    }

    int choice;
    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Показать все даты\n";
        cout << "2. Показать самую раннюю дату\n";
        cout << "3. Показать самую позднюю дату\n";
        cout << "4. Показать даты по сезонам\n";
        cout << "5. Добавить новую дату\n";
        cout << "0. Выход\n";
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
                    cout << "Список дат пуст.\n";
                } else {
                    cout << "Список всех дат:\n";
                    for (int i = 0; i < count; ++i) {
                        formatDate(dates[i]);
                        cout << "\n";
                    }
                }
                break;

            case 2:
                if (count == 0) {
                    cout << "Список дат пуст.\n";
                } else {
                    Date earliest = dates[0];
                    for (int i = 1; i < count; ++i) {
                        if (compareDate(dates[i], earliest) < 0) earliest = dates[i];
                    }
                    cout << "Самая ранняя дата: ";
                    formatDate(earliest);
                    cout << "\n";
                }
                break;

            case 3:
                if (count == 0) {
                    cout << "Список дат пуст.\n";
                } else {
                    Date latest = dates[0];
                    for (int i = 1; i < count; ++i) {
                        if (compareDate(dates[i], latest) > 0) latest = dates[i];
                    }
                    cout << "Самая поздняя дата: ";
                    formatDate(latest);
                    cout << "\n";
                }
                break;

            case 4:
                if (count == 0) {
                    cout << "Список дат пуст.\n";
                } else {
                    showSeasons(dates, count);
                }
                break;

            case 5: {
                Date newDate = inputDate("Введите новую дату");
                if (isDateInRange(newDate, startDate, endDate)) {
                    if (count == capacity) {
                        resize(dates, capacity);
                    }
                    dates[count++] = newDate;
                    cout << "Дата успешно добавлена!\n";
                } else {
                    cout << "Ошибка: дата не входит в заданный диапазон.\n";
                }
                break;
            }

            case 0:
                break;

            default:
                cout << "Неверный выбор.\n";
                break;
        }
    } while (choice != 0);

    delete[] dates;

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

int compareDate(const Date& a, const Date& b) {
    if (a.year != b.year) return a.year < b.year ? -1 : 1;
    if (a.month != b.month) return a.month < b.month ? -1 : 1;
    if (a.day != b.day) return a.day < b.day ? -1 : 1;
    return 0;
}

bool isDateInRange(const Date& d, const Date& start, const Date& end) {
    return compareDate(d, start) >= 0 && compareDate(d, end) <= 0;
}

void formatDate(const Date& d) {
    cout << setfill('0') << setw(2) << d.day << '.' << setw(2) << d.month << '.' << d.year << setfill(' ');
}

int seasonCode(const Date& d) {
    int m = d.month;
    if (m == 12 || m == 1 || m == 2) return 0;
    if (m >= 3 && m <= 5) return 1;
    if (m >= 6 && m <= 8) return 2;
    return 3;
}

Date inputDate(const string& prompt) {
    Date d;
    while (true) {
        cout << prompt << " (ДД ММ ГГГГ): ";
        if (cin >> d.day >> d.month >> d.year && isValidDate(d.day, d.month, d.year)) {
            return d;
        }
        cout << "Ошибка: некорректная дата.\n";
        cin.clear();
        string dummy;
        getline(cin, dummy);
    }
}

void resize(Date*& dates, int& capacity) {
    int newCapacity = capacity * 2;
    Date* newDates = new Date[newCapacity];
    for (int i = 0; i < capacity; ++i) {
        newDates[i] = dates[i];
    }
    delete[] dates;
    dates = newDates;
    capacity = newCapacity;
}

void showSeasons(const Date* dates, int count) {
    const char* titles[] = {
        "Зима (декабрь — февраль):",
        "Весна (март — май):",
        "Лето (июнь — август):",
        "Осень (сентябрь — ноябрь):"
    };

    for (int s = 0; s < 4; ++s) {
        cout << titles[s] << "\n";
        bool found = false;
        for (int i = 0; i < count; ++i) {
            if (seasonCode(dates[i]) == s) {
                formatDate(dates[i]);
                cout << "\n";
                found = true;
            }
        }
        if (!found) cout << "(нет дат)\n";
        cout << "\n";
    }
}

Date generateRandomDate(const Date& start, const Date& end) {
    Date d;
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    
    while (true) {
        d.year = start.year + (rand() % (end.year - start.year + 1));
        d.month = 1 + (rand() % 12);
        
        int maxDay = daysInMonth[d.month];
        if (d.month == 2 && isLeapYear(d.year)) maxDay = 29;
        
        d.day = 1 + (rand() % maxDay);
        
        if (isDateInRange(d, start, end)) return d;
    }
}
