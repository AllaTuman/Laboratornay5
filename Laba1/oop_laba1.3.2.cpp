#include <iostream>
#include <string>

using namespace std;

class Library {
private:
	string AuthorName;
	string BookName;
	string type;

public:
	Library(string AuthorName1, string BookName1, string type1) {
		while (AuthorName1.empty()) {
			cout << "Введите имя автора (нельзя пустое): ";
			getline(cin, AuthorName1);
		}
		while (BookName1.empty()) {
			cout << "Введите название книги (нельзя пустое): ";
			getline(cin, BookName1);
		}
		AuthorName = AuthorName1;
		BookName = BookName1;
		type = type1;
	}

	void DataBook() {
		cout << "Автор:" << AuthorName << "Название книги:" << BookName << "Тип:" << type << endl;
	}
	string RetType() {
		return type;
	}
};

void SchetSw(Library spisoc[], int size)
{
	int chud = 0, tech = 0;
	for (int i = 0; i < size; i++) {
		string title = spisoc[i].RetType();
		char b1 = title[0];

		switch (b1) {
		case 'х':
			chud++;
			break;
		case 'т':
			tech++;
			break;
		}
	}
	cout << "Результат подсчета через оператор switch" << endl;
	cout << "Художественная литература = " << chud << endl;
	cout << "Техническая литература = " << tech << endl;
}

void Schet(Library spisoc[], int size) {
	int chud = 0, tech = 0;
	for (int i = 0; i < size; i++) {
		string title = spisoc[i].RetType();
		if (title == "художественная") {
			chud++;
		}
		else if (title == "техническая") {
			tech++;
		}
	}
	cout << "Результат подсчета НЕ через оператор switch" << endl;
	cout << "Художественная литература = " << chud << endl;
	cout << "Техническая литература = " << tech << endl;
}

int main()
{
	setlocale(LC_ALL, "Ru");
	int const size = 8;
	Library spisoc[size] = {
		Library("Уильям Сатклифф", "Новенький", "художественная"),
		Library("Чарльз Платт", "Электроника для начинающих", "техническая"),
		Library("Нил Стросс, Мэрилин Мэнсон", "Marilyn Manson: долгий, трудный путь из ада", "художественная"),
		Library("Р.Е.Глинер, В.И.Астащенко", "Введение в технологию поверхностного упрочнения металла", "техническая"),
		Library("Чак Паланик", "Бойцовский клуб", "художественная"),
		Library("Ш.М.Коган", "Электронный шум и флуктуации в твердых телах", "техническая"),
		Library("Джеймс Джойс", "Улисс", "художественная"),
		Library("Я.И.Перельман", "Занимательная механика", "техническая")
	};

	SchetSw(spisoc, size);
	Schet(spisoc, size);
}
