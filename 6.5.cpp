#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

void setData(int&, string&, string&);
string numberToWords(int);
void generateNumbers(int*, int);
void saveFiles(int*, int, const string&, const string&);

int main() {
    int count;
    string file1Name, file2Name;


    srand((time(0)));

    setData(count, file1Name, file2Name);

    if (count <= 0) {
        cout << "Количество чисел должно быть больше 0." << endl;
        return 0;
    }

    int* numbers = new int[count];

    generateNumbers(numbers, count);
    saveFiles(numbers, count, file1Name, file2Name);

    delete[] numbers;

    cout << "\nГотово!" << endl;
    cout << "Файл 1 (числа): " << file1Name << endl;
    cout << "Файл 2 (слова): " << file2Name << endl;

    return 0;
}

void setData(int& count, string& file1Name, string& file2Name) {
    cout << "Сколько случайных чисел нужно генерировать? ";
    while (!(cin >> count) || count < 0) {
        cout << "Пожалуйста, введите положительное целое число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cout << "Введите имя первого файла (для целых чисел): ";
    cin >> file1Name;
    cout << "Введите имя второго файла (для словесного написания): ";
    cin >> file2Name;
}

void generateNumbers(int* numbers, int count) {
    for (int i = 0; i < count; ++i) {
        numbers[i] = rand() % 999999 + 1;
    }
}

void saveFiles(int* numbers, int count, const string& f1Name, const string& f2Name) {
    ofstream f1(f1Name);
    ofstream f2(f2Name);

    if (!f1.is_open() || !f2.is_open()) {
        cerr << "Ошибка открытия файлов для записи!" << endl;
        if (f1.is_open()) f1.close();
        if (f2.is_open()) f2.close();
        return;
    }

    for (int i = 0; i < count; ++i) {
        f1 << numbers[i] << endl;
        f2 << numbers[i] << " - " << numberToWords(numbers[i]) << endl;
    }

    f1.close();
    f2.close();
}

string numberToWords(int n) {
    if (n == 0) return "ноль";

    string ones[] = {"", "один", "два", "три", "четыре", "пять", "шесть", "семь", "восемь", "девять"};
    string onesF[] = {"", "одна", "две", "три", "четыре", "пять", "шесть", "семь", "восемь", "девять"};
    string teens[] = {"десять", "одиннадцать", "двенадцать", "тринадцать", "четырнадцать", "пятнадцать", "шестнадцать", "семнадцать", "восемнадцать", "девятнадцать"};
    string tens[] = {"", "", "двадцать", "тридцать", "сорок", "пятьдесят", "шестьдесят", "семьдесят", "восемьдесят", "девяносто"};
    string hundreds[] = {"", "сто", "двести", "триста", "четыреста", "пятьсот", "шестьсот", "семьсот", "восемьсот", "девятьсот"};

    string result = "";

    int thousands = n / 1000;
    if (thousands > 0) {
        if (thousands >= 100) {
            result += hundreds[thousands / 100] + " ";
            thousands %= 100;
        }
        if (thousands >= 20) {
            result += tens[thousands / 10] + " ";
            thousands %= 10;
        }
        if (thousands >= 10) {
            result += teens[thousands - 10] + " ";
            thousands = 0;
        }
        if (thousands > 0) {
            result += onesF[thousands] + " ";
        }

        int lastDigit = (n / 1000) % 10;
        int lastTwoDigits = (n / 1000) % 100;
        if (lastTwoDigits >= 11 && lastTwoDigits <= 19) {
            result += "тысяч ";
        } else if (lastDigit == 1) {
            result += "тысяча ";
        } else if (lastDigit >= 2 && lastDigit <= 4) {
            result += "тысячи ";
        } else {
            result += "тысяч ";
        }
    }

    int remainder = n % 1000;
    if (remainder > 0) {
        if (remainder >= 100) {
            result += hundreds[remainder / 100] + " ";
            remainder %= 100;
        }
        if (remainder >= 20) {
            result += tens[remainder / 10] + " ";
            remainder %= 10;
        }
        if (remainder >= 10) {
            result += teens[remainder - 10] + " ";
            remainder = 0;
        }
        if (remainder > 0) {
            result += ones[remainder] + " ";
        }
    }

    if (result != "" && result[result.length() - 1] == ' ') {
        result.erase(result.length() - 1, 1);
    }

    return result;
}