#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ========== БАЗОВЫЙ КЛАСС ==========
class Transport {
protected:
    string name;
    int speed;
    
public:
    Transport(string n, int s) : name(n), speed(s) {
        cout << "[+] Создан транспорт: " << name << endl;
    }
    
    virtual ~Transport() {
        cout << "[-] Удалён транспорт: " << name << endl;
    }
    
    // Виртуальный метод - движение (будет переопределён)
    virtual void move() const {
        cout << name << " движется со скоростью " << speed << " км/ч" << endl;
    }
    
    // Виртуальный метод - остановка (будет переопределён)
    virtual void stop() const {
        cout << name << " остановился" << endl;
    }
    
    // Невиртуальный метод - общий для всех
    void showInfo() const {
        cout << "Транспорт: " << name << ", скорость: " << speed << " км/ч" << endl;
    }
    
    string getName() const { return name; }
    int getSpeed() const { return speed; }
};

// ========== ПРОИЗВОДНЫЙ КЛАСС: МАШИНА ==========
class Car : public Transport {
private:
    string brand;      // марка машины
    int doorsCount;    // количество дверей
    
public:
    Car(string n, int s, string b, int doors) 
        : Transport(n, s), brand(b), doorsCount(doors) {
        cout << "   --> Машина марки " << brand << ", дверей: " << doors << endl;
    }
    
    ~Car() {
        cout << "   --> Машина " << name << " удалена" << endl;
    }
    
    void move() const override {
        cout << "Машина " << name << " (марка " << brand << ") едет по дороге со скоростью " << speed << " км/ч" << endl;
    }
    
    void stop() const override {
        cout << "Машина " << name << " нажала на тормоз и остановилась" << endl;
    }
    
    // Специфичный метод для машин
    void openTrunk() const {
        cout << "Багажник машины " << name << " открыт" << endl;
    }
};

// ========== ПРОИЗВОДНЫЙ КЛАСС: ВЕЛОСИПЕД ==========
class Bicycle : public Transport {
private:
    bool hasBell;      // есть ли звонок
    
public:
    Bicycle(string n, int s, bool bell) 
        : Transport(n, s), hasBell(bell) {
        cout << "   --> Велосипед, звонок: " << (hasBell ? "есть" : "нет") << endl;
    }
    
    ~Bicycle() {
        cout << "   --> Велосипед " << name << " удалён" << endl;
    }
    
    void move() const override {
        cout << "Велосипед " << name << " крутит педали, скорость " << speed << " км/ч" << endl;
    }
    
    void stop() const override {
        cout << "Велосипед " << name << " нажал на тормоза и остановился" << endl;
    }
    
    // Специфичный метод для велосипедов
    void ringBell() const {
        if (hasBell) {
            cout << "Дзынь-дзынь! Звонок велосипеда " << name << endl;
        } else {
            cout << "У велосипеда " << name << " нет звонка" << endl;
        }
    }
};

// ========== ПРОИЗВОДНЫЙ КЛАСС: АВТОБУС ==========
class Bus : public Transport {
private:
    int passengerCount;    // количество пассажиров
    
public:
    Bus(string n, int s, int passengers) 
        : Transport(n, s), passengerCount(passengers) {
        cout << "   --> Автобус, пассажиров: " << passengers << endl;
    }
    
    ~Bus() {
        cout << "   --> Автобус " << name << " удалён" << endl;
    }
    
    void move() const override {
        cout << "Автобус " << name << " везёт " << passengerCount 
             << " пассажиров, скорость " << speed << " км/ч" << endl;
    }
    
    void stop() const override {
        cout << "Автобус " << name << " остановился на остановке" << endl;
    }
    
    // Специфичный метод для автобусов
    void boardPassenger() {
        passengerCount++;
        cout << "Пассажир зашёл в автобус " << name 
             << ". Теперь пассажиров: " << passengerCount << endl;
    }
    
    int getPassengerCount() const { return passengerCount; }
};

// ========== ФУНКЦИЯ ДЛЯ ДЕМОНСТРАЦИИ ПОЛИМОРФИЗМА ==========
void demoPolymorphism(Transport* t) {
    cout << "\n--- ПОЛИМОРФИЗМ В ДЕЙСТВИИ ---" << endl;
    t->showInfo();
    t->move();
    t->stop();
}

// ========== ГЛАВНАЯ ФУНКЦИЯ ==========
int main() {
   setlocale( LC_ALL, "ru_RU.UTF-8" );
    
    cout << "======================================" << endl;
    cout << "   ТРАНСПОРТ: Демонстрация ООП" << endl;
    cout << "======================================\n" << endl;
    
    // 1. СОЗДАНИЕ ОБЪЕКТОВ
    cout << "1. СОЗДАЁМ ОБЪЕКТЫ:\n" << endl;
    Car car("Внедорожник", 120, "Toyota", 4);
    cout << endl;
    
    Bicycle bike("Спортивный", 25, true);
    cout << endl;
    
    Bus bus("Городской", 60, 15);
    cout << "\n" << endl;
    
    // 2. ПРЯМОЙ ВЫЗОВ МЕТОДОВ
    cout << "2. ПРЯМОЙ ВЫЗОВ МЕТОДОВ:\n" << endl;
    
    cout << "=== МАШИНА ===" << endl;
    car.move();
    car.stop();
    car.openTrunk();
    
    cout << "\n=== ВЕЛОСИПЕД ===" << endl;
    bike.move();
    bike.stop();
    bike.ringBell();
    
    cout << "\n=== АВТОБУС ===" << endl;
    bus.move();
    bus.stop();
    bus.boardPassenger();
    bus.boardPassenger();
    
    // 3. ПОЛИМОРФИЗМ (ВЫЗОВ ЧЕРЕЗ УКАЗАТЕЛИ)
    cout << "\n\n3. ПОЛИМОРФИЗМ (обработка через массив указателей):\n" << endl;
    
    vector<Transport*> transports;
    transports.push_back(&car);
    transports.push_back(&bike);
    transports.push_back(&bus);
    
    for (Transport* t : transports) {
        demoPolymorphism(t);
    }
    
    // 4. ПРОВЕРКА УНИКАЛЬНЫХ МЕТОДОВ ЧЕРЕЗ ПРИВЕДЕНИЕ ТИПОВ
    cout << "\n\n4. ВЫЗОВ СПЕЦИФИЧНЫХ МЕТОДОВ:\n" << endl;
    
    for (Transport* t : transports) {
        // Пытаемся привести к каждому типу
        Car* carPtr = dynamic_cast<Car*>(t);
        if (carPtr) {
            cout << "Машина " << carPtr->getName() << ": ";
            carPtr->openTrunk();
            continue;
        }
        
        Bicycle* bikePtr = dynamic_cast<Bicycle*>(t);
        if (bikePtr) {
            cout << "Велосипед " << bikePtr->getName() << ": ";
            bikePtr->ringBell();
            continue;
        }
        
        Bus* busPtr = dynamic_cast<Bus*>(t);
        if (busPtr) {
            cout << "Автобус " << busPtr->getName() << ": ";
            busPtr->boardPassenger();
        }
    }
    
    cout << "\n\n======================================" << endl;
    cout << "            КОНЕЦ ПРОГРАММЫ" << endl;
    cout << "======================================" << endl;
    
    return 0;
}