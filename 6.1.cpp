#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

void setData(string&, string&);
void generateFile(const string&);
void addToFile(const string&);
void showFile(const string&);
void showData(ofstream&, bool, double, int*, int, int, int, bool, double, double, bool, double, int, int, int*, int);

bool taskA(ifstream&, double&, int*&, int&);
void taskB(ifstream&, int&, int&);
bool taskV(ifstream&, double&, double&);
bool taskG(ifstream&, double&, int&, int&);
bool taskD(ifstream&, int*&, int&);

int main() {
    srand(time(0));

    string inputFileName;
    string outputFileName;

    setData(inputFileName, outputFileName);
    generateFile(inputFileName);

    int choice;
    do {
        cout << "\n========== МЕНЮ ==========" << endl;
        cout << "1. Задание а) Среднее арифметическое (кратные 3 и не 7)" << endl;
        cout << "2. Задание б) Количество чётных и сумма нечётных" << endl;
        cout << "3. Задание в) Модуль суммы и квадрат произведения" << endl;
        cout << "4. Задание г) Среднее геометрическое min и max" << endl;
        cout << "5. Задание д) Количество удвоенных нечётных чисел" << endl;
        cout << "6. Выполнить все задания и сохранить в файл" << endl;
        cout << "7. Перегенерировать входной файл" << endl;
        cout << "8. Добавить числа в существующий файл" << endl;
        cout << "9. Показать содержимое входного файла" << endl;
        cout << "0. Выход" << endl;
        cout << "Введите ваш выбор: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice >= 1 && choice <= 5) {
            ifstream basein(inputFileName);
            if (!basein.is_open()) {
                cerr << "Не удалось открыть файл для чтения: " << inputFileName << endl;
                continue;
            }

            cout << fixed << setprecision(3);
            switch (choice) {
                case 1: {
                    double averageA = 0.0;
                    int* numbersA = nullptr;
                    int countA = 0;
                    if (taskA(basein, averageA, numbersA, countA)) {
                        cout << "Результат а): Среднее арифметическое = " << averageA << endl;
                        cout << "Числа: ";
                        for (int i = 0; i < countA; ++i) cout << numbersA[i] << (i == countA - 1 ? "" : ", ");
                        cout << endl;
                        delete[] numbersA;
                    } else {
                        cout << "Результат а): Подходящих чисел нет." << endl;
                    }
                    break;
                }
                case 2: {
                    int even = 0, oddSum = 0;
                    taskB(basein, even, oddSum);
                    cout << "Результат б): Количество чётных: " << even << ", сумма нечётных: " << oddSum << endl;
                    break;
                }
                case 3: {
                    double absSum = 0.0, squareProduct = 0.0;
                    if (taskV(basein, absSum, squareProduct))
                        cout << "Результат в): Модуль суммы: " << absSum << ", квадрат произведения: " << squareProduct << endl;
                    else
                        cout << "Результат в): Нет данных для расчёта." << endl;
                    break;
                }
                case 4: {
                    double geometricMean = 0.0;
                    int minG = 0, maxG = 0;
                    if (taskG(basein, geometricMean, minG, maxG))
                        cout << "Результат г): Среднее геометрическое min (" << minG << ") и max (" << maxG << ") = " << geometricMean << endl;
                    else
                        cout << "Результат г): Не определено." << endl;
                    break;
                }
                case 5: {
                    int* numbersD = nullptr;
                    int countD = 0;
                    if (taskD(basein, numbersD, countD)) {
                        cout << "Результат д): Количество удвоенных нечётных чисел: " << countD << endl;
                        cout << "Числа: ";
                        for (int i = 0; i < countD; ++i) cout << numbersD[i] << (i == countD - 1 ? "" : ", ");
                        cout << endl;
                        delete[] numbersD;
                    } else {
                        cout << "Результат д): Нечётных чисел нет." << endl;
                    }
                    break;
                }
            }
            basein.close();
        } else if (choice == 6) {
            ifstream basein;
            ofstream baseout;

            double averageA = 0.0;
            int* numbersA = nullptr;
            int countA = 0;
            basein.open(inputFileName);
            bool hasAverageA = taskA(basein, averageA, numbersA, countA);
            basein.close();

            basein.open(inputFileName);
            int even = 0, oddSum = 0;
            taskB(basein, even, oddSum);
            basein.close();

            basein.open(inputFileName);
            double absSum = 0.0, squareProduct = 0.0;
            bool hasSumProduct = taskV(basein, absSum, squareProduct);
            basein.close();

            basein.open(inputFileName);
            double geometricMean = 0.0;
            int minG = 0, maxG = 0;
            bool hasGeometricMean = taskG(basein, geometricMean, minG, maxG);
            basein.close();

            basein.open(inputFileName);
            int* numbersD = nullptr;
            int countD = 0;
            taskD(basein, numbersD, countD);
            basein.close();

            baseout.open(outputFileName);
            if (!baseout.is_open()) {
                cerr << "Не удалось открыть файл для записи: " << outputFileName << endl;
            } else {
                showData(baseout, hasAverageA, averageA, numbersA, countA, even, oddSum, hasSumProduct, absSum, squareProduct,
                         hasGeometricMean, geometricMean, minG, maxG, numbersD, countD);
                baseout.close();
                cout << "Задание 6.1 выполнено. Все результаты сохранены в: " << outputFileName << endl;
            }

            delete[] numbersA;
            delete[] numbersD;
        }
 else if (choice == 7) {
            generateFile(inputFileName);
        } else if (choice == 8) {
            addToFile(inputFileName);
        } else if (choice == 9) {
            showFile(inputFileName);
        } else {
            cout << "Неверный выбор. Попробуйте еще раз." << endl;
        }

    } while (choice != 0);

    return 0;
}

void setData(string& inputFileName, string& outputFileName) {
    cout << "Введите имя входного файла: ";
    cin >> inputFileName;
    cout << "Введите имя выходного файла: ";
    cin >> outputFileName;
}

void generateFile(const string& fileName) {
    int count, minVal, maxVal;
    cout << "\n--- Генерация данных ---" << endl;
    cout << "Сколько чисел сгенерировать? ";
    cin >> count;
    cout << "Введите минимальное значение диапазона: ";
    cin >> minVal;
    cout << "Введите максимальное значение диапазона: ";
    cin >> maxVal;

    if (minVal > maxVal) swap(minVal, maxVal);

    ofstream fout(fileName);
    if (!fout.is_open()) {
        cerr << "Ошибка создания файла!" << endl;
        return;
    }

    for (int i = 0; i < count; ++i) {
        fout << rand() % (maxVal - minVal + 1) + minVal << (i == count - 1 ? "" : " ");
    }
    fout.close();
    cout << "Файл успешно создан." << endl;
}

void addToFile(const string& fileName) {
    int count, minVal, maxVal;
    cout << "\n--- Добавление данных ---" << endl;
    cout << "Сколько чисел добавить? ";
    cin >> count;
    cout << "Введите минимальное значение: ";
    cin >> minVal;
    cout << "Введите максимальное значение: ";
    cin >> maxVal;

    if (minVal > maxVal) swap(minVal, maxVal);

    ofstream fout(fileName, ios::app);
    if (!fout.is_open()) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }

    for (int i = 0; i < count; ++i) {
        fout << " " << rand() % (maxVal - minVal + 1) + minVal;
    }
    fout.close();
    cout << "Числа успешно добавлены." << endl;
}

void showFile(const string& fileName) {
    ifstream fin(fileName);
    if (!fin.is_open()) {
        cerr << "Не удалось открыть файл для чтения!" << endl;
        return;
    }

    cout << "\n--- Содержимое файла " << fileName << " ---" << endl;
    int number;
    int count = 0;
    while (fin >> number) {
        cout << setw(6) << number << ( ++count % 10 == 0 ? "\n" : " " );
    }
    if (count % 10 != 0) cout << endl;
    cout << "------------------------------------------" << endl;
    cout << "Всего чисел: " << count << endl;
    fin.close();
}

bool taskA(ifstream& basein, double& average, int*& numbers, int& count) {
    count = 0;
    int number;
    long long sum = 0;

    while (basein >> number) {
        if (number % 3 == 0 && number % 7 != 0) {
            sum += number;
            count++;
        }
    }

    if (count == 0) return false;

    average = (double)sum / count;
    numbers = new int[count];

    basein.clear();
    basein.seekg(0, ios::beg);

    int i = 0;
    while (basein >> number) {
        if (number % 3 == 0 && number % 7 != 0) {
            numbers[i++] = number;
        }
    }
    return true;
}

void taskB(ifstream& basein, int& even, int& oddSum) {
    even = 0;
    oddSum = 0;
    int number = 0;

    while (basein >> number) {
        if (number % 2 == 0) {
            ++even;
        } else {
            oddSum += number;
        }
    }
}

bool taskV(ifstream& basein, double& absSum, double& squareProduct) {
    int totalSum = 0;
    double product = 1.0;
    bool hasNumbers = false;
    int number = 0;

    while (basein >> number) {
        hasNumbers = true;
        totalSum += number;
        product *= number;
    }

    if (!hasNumbers) {
        return false;
    }

    absSum = abs((double)totalSum);
    squareProduct = product * product;
    return true;
}

bool taskG(ifstream& basein, double& geometricMean, int& minValue, int& maxValue) {
    int number = 0;
    bool first = true;

    while (basein >> number) {
        if (first) {
            minValue = number;
            maxValue = number;
            first = false;
        } else {
            if (number < minValue) minValue = number;
            if (number > maxValue) maxValue = number;
        }
    }

    if (first) return false;

    geometricMean = sqrt(abs((double)minValue) * abs((double)maxValue));
    return true;
}

bool taskD(ifstream& basein, int*& doubledOdds, int& count) {
    count = 0;
    int number;

    while (basein >> number) {
        if (number % 2 != 0) {
            count++;
        }
    }

    if (count == 0) return false;

    doubledOdds = new int[count];

    basein.clear();
    basein.seekg(0, ios::beg);
    int i = 0;
    while (basein >> number) {
        if (number % 2 != 0) {
            doubledOdds[i++] = number * 2;
        }
    }
    return true;
}

void showData(ofstream& baseout, bool hasAverageA, double averageA, int* numbersA, int countA, int even, int oddSum,
              bool hasSumProduct, double absSum, double squareProduct, bool hasGeometricMean,
              double geometricMean, int minG, int maxG, int* numbersD, int countD) {
    baseout << fixed << setprecision(3);

    if (hasAverageA) {
        baseout << "a) Среднее арифметическое (кратные 3 и не кратные 7): " << averageA << "\n   Числа: ";
        for (int i = 0; i < countA; ++i) baseout << numbersA[i] << (i == countA - 1 ? "" : ", ");
        baseout << '\n';
    } else {
        baseout << "a) Подходящих чисел для среднего арифметического нет.\n";
    }

    baseout << "б) Количество чётных: " << even << ", сумма нечётных: " << oddSum << '\n';

    if (hasSumProduct) {
        baseout << "в) Модуль суммы: " << absSum << ", квадрат произведения: " << squareProduct << '\n';
    } else {
        baseout << "в) Нет данных для суммы и произведения.\n";
    }

    if (hasGeometricMean) {
        baseout << "г) Среднее геометрическое min (" << minG << ") и max (" << maxG << "): " << geometricMean << '\n';
    } else {
        baseout << "г) Среднее геометрическое не определено.\n";
    }

    if (countD > 0) {
        baseout << "д) Количество удвоенных нечётных чисел: " << countD << "\n   Числа: ";
        for (int i = 0; i < countD; ++i) baseout << numbersD[i] << (i == countD - 1 ? "" : ", ");
        baseout << '\n';
    } else {
        baseout << "д) Нечётных чисел нет.\n";
    }
}
