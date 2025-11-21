#include <iostream>
#include <string>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

class Publication {
private:
    string title;
    float price;
public:
    Publication() {
        title = "";
        price = 0.0f;
    }
    Publication(string title1, float price1) {
        title = title1;
        price = price1;
    }
    void getdata() {
        cout << "Введите название: " << endl;
        getline(cin, title);
        cout << "Введите цену: " << endl;
        cin >> price;
    }
    void putdata() {
        cout << "Название книги: " << title << endl;
        cout << "Цена книги: " << price << endl;
    }
};
class Sales {
private:
    float sale[3];
public:
    Sales() {
        for (int i = 0; i < 3; i++)
            sale[i] = 0.0f;
    }

    void getdata() {
        cout << "Введите продажи за последние 3 месяца: " << endl;
        for (int i = 0; i < 3; i++) {
            cin >> sale[i];
        }
    }
    void putdata() {
        cout << "Продажи за последние 3 месяца: " << endl;
        for (int i = 0; i < 3; i++) {
            cout << sale[i] << "\t";
        }
    }
};

class Book : public Publication, public Sales {
private:
    long pages;
public:
    void getdata() {
        Publication::getdata();
        Sales::getdata();
        cout << "Введите количество страниц: " << endl;
        cin >> pages;
    }
    void putdata() {
        Publication::putdata();
        Sales::putdata();
        cout << endl << "Количество страниц: " << pages << endl;
    }
};

class Type : public Publication, public Sales {
private:
    long minuts;
public:
    void getdata() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очищаем остаток потока
        Publication::getdata();
        Sales::getdata();
        cout << "Введите время записи книги в минутах: " << endl;
        cin >> minuts;
    }
    void putdata() {
        Publication::putdata();
        Sales::putdata();
        cout << endl << "Количество минут: " << minuts << endl;
    }
};


int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    Book str;
    Type audi;
    cout << "Данные книги: " << endl;
    cout << "Введите данные для печатной книги: " << endl;
    str.getdata();
    cout << "Введите данные для аудикниги: " << endl;
    audi.getdata();
    cout << "Печатная книга: " << endl;
    str.putdata();
    cout << "--------------------------" << endl;
    cout << "Аудикнига: " << endl;
    audi.putdata();
}
