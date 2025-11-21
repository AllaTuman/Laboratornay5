#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Ru");
	const int n = 10;

	double* A = new double[n];
	srand(time(NULL));
	for (int i = 0; i < n; i++) {
		A[i] = (rand() % 2001 - 1000) / 10.0;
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
