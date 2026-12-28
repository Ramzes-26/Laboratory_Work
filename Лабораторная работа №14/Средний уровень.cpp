#include <iostream>

// Средний уровень, вариант 6, ЛР №14.
// Конструктор копирования переносит и значение счетчика, и обе границы диапазона.
class Counter {
private:
    int value;
    int minValue;
    int maxValue;

public:
    Counter() : value(0), minValue(0), maxValue(100) {
        std::cout << "Counter(): создан счетчик по умолчанию\n";
    }

    Counter(int initialValue, int minimum, int maximum)
        : value(initialValue), minValue(minimum), maxValue(maximum) {
        if (minValue > maxValue) {
            minValue = 0;
            maxValue = 100;
        }
        if (value < minValue) value = minValue;
        if (value > maxValue) value = maxValue;
        std::cout << "Counter(value, min, max): создан счетчик\n";
    }

    Counter(const Counter& other)
        : value(other.value), minValue(other.minValue), maxValue(other.maxValue) {
        std::cout << "Counter(const Counter&): скопировано значение и диапазон\n";
    }

    ~Counter() {
        std::cout << "~Counter(): уничтожен счетчик со значением " << value << '\n';
    }

    void set(int newValue, int minimum, int maximum) {
        if (minimum > maximum) return;
        minValue = minimum;
        maxValue = maximum;
        if (newValue < minValue) value = minValue;
        else if (newValue > maxValue) value = maxValue;
        else value = newValue;
    }

    void increment() {
        if (value < maxValue) ++value;
    }

    void decrement() {
        if (value > minValue) --value;
    }

    void reset() { value = minValue; }
    int getValue() const { return value; }

    void print() const {
        std::cout << "value=" << value << ", range=[" << minValue << ", " << maxValue << "]\n";
    }
};

void showByValue(Counter counter) {
    std::cout << "Внутри функции (передача по значению): ";
    counter.print();
}

int main() {
    setlocale(LC_ALL, "RU");
    Counter original(5, 0, 10);
    std::cout << "Исходный счетчик: ";
    original.print();

    Counter copy = original; // Демонстрация конструктора копирования.
    copy.increment();
    copy.increment();

    std::cout << "После изменения копии:\n";
    std::cout << "Оригинал: "; original.print();
    std::cout << "Копия: "; copy.print();

    showByValue(original); // Дополнительная демонстрация вызова копирования.
    std::cout << "Значение оригинала через getValue(): " << original.getValue() << '\n';
    return 0;
}
