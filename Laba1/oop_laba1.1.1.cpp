#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
int main()
{
	setlocale(LC_ALL, "Ru");
	int n = 0;

	while (n <= 0) {
		cout << "Введите количество чисел в массиве" << endl;
		cin >> n;
	}
	int* A = new int[n];
	srand(time(NULL));
	for (int i = 0; i < n; i++) {
		A[i] = rand() % 201 - 100;
	}
	for (int i = 0; i < n; i++) {
		cout << A[i] << "\t";
	}
	cout << "\nАдрес начала массива: " << &A[0] << endl;

	for (int i = 0; i < n; i++) {
		cout << "Элемент " << i + 1 << "\t" << "Расстояние от начала массива\t" << &A[i] - &A[0] << endl;
	}
	delete[] A;
	return 0;

}
