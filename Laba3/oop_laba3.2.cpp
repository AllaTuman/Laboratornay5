#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

class Base {
protected:
    Base() = default;
public:
    virtual ~Base() = default;
    virtual void Print() const = 0;

    template<typename T, typename... Args>
    friend T* CreateObject(Args&&... args);
};

class Derived : public Base {
protected:
    int data;
    Derived(int de) : data(de) {}
public:
    virtual void Print() const override {
        cout << "Derived объект = " << data << endl;
    }
    template<typename T, typename... Args>
    friend T* CreateObject(Args&&... args);
};

class BaseObj : public Base {
protected:
    int data;
    BaseObj(int d) : data(d) {}
public:
    void Print() const override {
        cout << "Base объект = " << data << endl;
    }

    template<typename T, typename... Args>
    friend T* CreateObject(Args&&... args);
};


template<typename T, typename... Args>
T* CreateObject(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

void add(vector<Base*>& storage, Base* obj) {
    storage.push_back(obj);
}

int main() {
    setlocale(LC_ALL, "Ru");
    srand(static_cast<unsigned>(time(0)));

    vector<Base*> storage;

    for (int i = 0; i < 5; ++i) {
        int rnd = rand() % 100;
        if (rnd % 2 == 0) {
            add(storage, CreateObject<Derived>(rnd));
        }
        else {
            add(storage, CreateObject<BaseObj>(rnd));
        }
    }

    cout << "Содержимое хранилища:\n";
    for (auto obj : storage) {
        (*obj).Print();
    }

    for (auto obj : storage) {
        delete obj;
    }
    storage.clear();

    return 0;
}
