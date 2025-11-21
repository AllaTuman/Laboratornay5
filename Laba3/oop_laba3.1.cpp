#include <iostream>
#include <vector>
using namespace std;


class Detail {
protected:
    Detail() = default;
public:
    virtual ~Detail() = default; //виртуальный деструктор
    virtual void Print() const = 0; //чисто виртуальная

    template<typename T, typename... Args>
    friend T* CreateObject(Args&&... args);
};

class Assembly : public Detail {
protected:
    int part;
    Assembly(int count) : part(count) {}
public:
    virtual void Print() const override {
        std::cout << "Сборка из " << part << " деталей\n";
    }

    template<typename T, typename... Args>
    friend T* CreateObject(Args&&... args);
};

template<typename T, typename... Args>
T* CreateObject(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

int main() {
    setlocale(LC_ALL, "Ru");
    vector<Detail*> storage;
    storage.push_back(CreateObject<Assembly>(1));
    storage.push_back(CreateObject<Assembly>(2));
    storage.push_back(CreateObject<Assembly>(4));
    for (auto obj : storage) {
        (*obj).Print();
    }
    for (auto obj : storage) {
        delete obj;
    }
}
