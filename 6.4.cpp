#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void setData(string&, string&);
void formatText(ifstream&, ofstream&, int);

int main() {
    string inputFileName;
    string outputFileName;

    setData(inputFileName, outputFileName);

    ifstream basein(inputFileName);
    if (!basein.is_open()) {
        cerr << "Ошибка открытия входного файла: "
             << inputFileName << endl;
        return 1;
    }

    ofstream baseout(outputFileName);
    if (!baseout.is_open()) {
        cerr << "Ошибка открытия выходного файла: "
             << outputFileName << endl;
        basein.close();
        return 1;
    }

    formatText(basein, baseout, 60);

    basein.close();
    baseout.close();

    cout << "Форматирование завершено. "
         << "Результат записан в файл: "
         << outputFileName << endl;

    return 0;
}

void setData(string& inputFileName, string& outputFileName) {
    cout << "Введите имя входного файла: ";
    cin >> inputFileName;

    cout << "Введите имя выходного файла: ";
    cin >> outputFileName;
}

void formatText(ifstream& basein, ofstream& baseout, int maxWidth) {
    char ch;
    int currentWidth;

    currentWidth = 0;

    baseout << "    ";
    currentWidth = 4;

    while (basein.get(ch)) {

        if (ch == '$') {
            baseout << "\n    ";
            currentWidth = 4;
        }
        else if (ch == '\n' || ch == '\r' || ch == '\t') {
            continue;
        }
        else {
            baseout << ch;
            currentWidth++;

            if (currentWidth == maxWidth) {
                baseout << '\n';
                currentWidth = 0;
            }
        }
    }
}