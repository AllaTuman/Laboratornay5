#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

template <typename T>
class PointerArray {
private:
    T** data;//массив указателей
    size_t size;//текущий размер
    size_t capacity;//вместимость

public:
    PointerArray(size_t initial_capacity = 10) : size(0), capacity(initial_capacity) {
        if (capacity <= 0) throw underflow_error("Емкость должна быть положительной");
        data = new T * [capacity]();
    }

    ~PointerArray() {
        for (size_t i = 0; i < size; ++i) {
            delete data[i];
        }
        delete[] data;
    }

    void add(T* item) {
        if (size >= capacity) {
            capacity *= 2;
            T** new_data = new T * [capacity];
            for (size_t i = 0; i < size; ++i) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
        }
        data[size++] = item;
    }

    // перегрузка оператора []
    T*& operator[](size_t index) {
        if (index >= size) {
            throw out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }



    // Получение размера
    size_t getSize() const { return size; }
    size_t getCapacity() const { return capacity; }
};

class Transport {
protected:
    string typeTransport;
    string brand;
    int maxSpeed;
    int year;
public:
    Transport(string tt, string brand1, int maxSp, int year1)
        : typeTransport(tt), brand(brand1), maxSpeed(maxSp), year(year1) {
        if (maxSpeed < 0) throw underflow_error("Скорость не может быть отрицательной");
        if (maxSpeed == 0) throw underflow_error("Скорость не может быть нулевой");
    }

    virtual ~Transport() {
        cout << "Transport удален: " << brand << endl;
    }

    virtual void displayInfo() const {
        cout << brand << " " << maxSpeed << " km/h, " << year << " year" << endl;
    }

    virtual double calculateTravelTime(double distance) const {
        if (distance < 0) throw underflow_error("Расстояние не может быть отрицательным");
        if (distance == 0) throw underflow_error("Расстояние не может быть нулевым");
        return distance / maxSpeed;
    }
};

class Bicycle : public Transport {
private:
    string typeB;
    int countWheels;
public:
    Bicycle(string tt, string brand1, int maxSp, int year1, string tb, int cw)
        : Transport(tt, brand1, maxSp, year1), typeB(tb), countWheels(cw) {}

    ~Bicycle() override {
        cout << "Bicycle удален: " << brand << endl;
    }

    void displayInfo() const override {
        cout << "\tBicycle: ";
        Transport::displayInfo();
        cout << "   Type: " << typeB << ", Wheels: " << countWheels << endl;
    }

    double calculateTravelTime(double distance) const override {
        if (distance < 0) throw underflow_error("Расстояние не может быть отрицательным");
        double baseTime = distance / maxSpeed;
        double fatigueFactor = 1.0 + (distance * 0.02);
        return baseTime * fatigueFactor;
    }
};

class Car : public Transport {
private:
    string fuelType;
    int horsePower;
public:
    Car(string tt, string brand1, int maxSp, int year1, string fuel, int hp)
        : Transport(tt, brand1, maxSp, year1), fuelType(fuel), horsePower(hp) {}

    ~Car() override {
        cout << "Car удален: " << brand << endl;
    }

    void displayInfo() const override {
        cout << "\tCar: ";
        Transport::displayInfo();
        cout << "   Fuel: " << fuelType << ", Horsepower: " << horsePower << " hp" << endl;
    }

    double calculateTravelTime(double distance) const override {
        if (distance < 0) throw underflow_error("Расстояние не может быть отрицательным");
        double baseTime = distance / maxSpeed;
        double trafficFactor = 1.25;
        return baseTime * trafficFactor;
    }
};

class Truck : public Transport {
private:
    double cargoCapacity;
    int axleCount;
public:
    Truck(string tt, string brand1, int maxSp, int year1, double capacity, int axles)
        : Transport(tt, brand1, maxSp, year1), cargoCapacity(capacity), axleCount(axles) {}

    ~Truck() override {
        cout << "Truck удален: " << brand << endl;
    }

    void displayInfo() const override {
        cout << "\tTruck: ";
        Transport::displayInfo();
        cout << "   Capacity: " << cargoCapacity << " tons, Axles: " << axleCount << endl;
    }

    double calculateTravelTime(double distance) const override {
        if (distance < 0) throw underflow_error("Расстояние не может быть отрицательным");
        double baseTime = distance / maxSpeed;
        double truckFactor = 1.5;
        double restTime = (distance / 500) * 0.5; // 30 минут отдыха каждые 500 км
        return baseTime * truckFactor + restTime;
    }
};

class Person {
private:
    string name;
    int age;
public:
    Person(string n, int a) : name(n), age(a) {
        if (age < 0) throw underflow_error("Возраст не может быть отрицательным");
    }

    void displayInfo() const {
        cout << "Person: " << name << ", Age: " << age << endl;
    }

    void introduce() const {
        cout << "Hello, I'm " << name << "!" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ru");

    cout << "1. Шаблонный класс с Transport:" << endl;
    PointerArray<Transport> transportArray;
    transportArray.add(new Bicycle("Bicycle", "Stels", 25, 2022, "Mountain", 2));
    transportArray.add(new Car("Car", "Toyota", 180, 2020, "Gasoline", 150));
    transportArray.add(new Truck("Truck", "Volvo", 120, 2019, 15.5, 3));
    transportArray.add(new Car("Car", "BMW", 220, 2021, "Diesel", 200));

    for (size_t i = 0; i < transportArray.getSize(); i++) {
        cout << "Элемент [" << i << "]: ";
        transportArray[i]->displayInfo();
    }

    cout << "\nРасчет времени поездки (100 км):" << endl;
    for (size_t i = 0; i < transportArray.getSize(); i++) {
        double time = transportArray[i]->calculateTravelTime(100);
        cout << "Время: " << time << " часов" << endl;
    }
    cout << endl;

    cout << "2. Шаблонный класс с Person:" << endl;
    PointerArray<Person> personArray;

    personArray.add(new Person("Sergey", 25));
    personArray.add(new Person("Dima", 30));
    personArray.add(new Person("Nastya", 35));

    cout << "Использование оператора [] с Person:" << endl;
    for (size_t i = 0; i < personArray.getSize(); i++) {
        cout << "Элемент [" << i << "]: ";
        personArray[i]->displayInfo();
    }

    cout << "Приветствия (class Person):" << endl;
    for (size_t i = 0; i < personArray.getSize(); i++) {
        personArray[i]->introduce();
    }
    cout << endl;

    // 3. исключение оператора [] (демонстрация) 
    cout << "3. Демонстрация исключений оператора []:" << endl;

    try {
        cout << "Попытка доступа к несуществующему элементу transportArray[10]:" << endl;
        transportArray[10]->displayInfo();
    }
    catch (const out_of_range& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    try {
        cout << "Попытка доступа к несуществующему элементу personArray[5]:" << endl;
        personArray[5]->displayInfo();
    }
    catch (const out_of_range& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    return 0;
}
