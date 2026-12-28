#include <iostream>

// Средний уровень, вариант 6, ЛР №13.
// Закрытые поля защищены от прямого изменения извне.
class Counter {
private:
    int value = 0;
    int minValue = 0;
    int maxValue = 100;

public:
    void set(int newValue, int newMin, int newMax) {
        if (newMin > newMax) {
            std::cout << "Ошибка: минимум больше максимума. Установлен диапазон [0, 100].\n";
            minValue = 0;
            maxValue = 100;
        }
        else {
            minValue = newMin;
            maxValue = newMax;
        }

        if (newValue < minValue) value = minValue;
        else if (newValue > maxValue) value = maxValue;
        else value = newValue;
    }

    void increment() {
        if (value < maxValue) ++value;
        else std::cout << "Достигнута верхняя граница счетчика.\n";
    }

    void decrement() {
        if (value > minValue) --value;
        else std::cout << "Достигнута нижняя граница счетчика.\n";
    }

    void reset() { value = minValue; }
    int getValue() const { return value; }

    void print() const {
        std::cout << "Значение: " << value
            << ", диапазон: [" << minValue << ", " << maxValue << "]\n";
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    Counter counter;
    counter.set(5, 0, 7);
    std::cout << "Исходное состояние: ";
    counter.print();

    counter.increment();
    counter.increment();
    counter.increment(); // Проверка верхней границы.
    std::cout << "После трех увеличений: ";
    counter.print();

    counter.decrement();
    std::cout << "После уменьшения: ";
    counter.print();

    counter.reset();
    std::cout << "После reset(): ";
    counter.print();
    std::cout << "getValue() = " << counter.getValue() << '\n';
    return 0;
}
