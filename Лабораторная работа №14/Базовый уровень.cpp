#include <iostream>
#include <string>

// Базовый уровень, вариант 6, ЛР №14.
// Добавлены конструктор по умолчанию, параметризованный конструктор и деструктор.
class Car {
public:
    std::string brand;
    int speed;
    Car() : brand("Unknown"), speed(0) {
        std::cout << "Вызван конструктор Car()\n";
    }

    Car(const std::string& carBrand, int carSpeed)
        : brand(carBrand), speed(carSpeed < 0 ? 0 : carSpeed) {
        std::cout << "Вызван параметризованный конструктор Car(" << brand << ")\n";
    }

    ~Car() {
        std::cout << "Вызван деструктор Car(" << brand << ")\n";
    }

    void set(const std::string& newBrand, int newSpeed) {
        brand = newBrand;
        speed = (newSpeed < 0) ? 0 : newSpeed;
    }

    void print() const {
        std::cout << "Марка: " << brand << ", скорость: " << speed << " км/ч\n";
    }

    void accelerate() {
        speed += 10;
        std::cout << "Ускорение на 10 км/ч.\n";
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    std::cout << "Создание объектов:\n";
    Car defaultCar;
    Car toyota("Toyota", 45);

    std::cout << "\nИспользование объектов:\n";
    defaultCar.print();
    toyota.print();
    toyota.accelerate();
    toyota.print();

    std::cout << "\nВыход из main: деструкторы вызовутся в обратном порядке.\n";
    return 0;
}
