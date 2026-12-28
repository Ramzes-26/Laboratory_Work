#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>

// Повышенный уровень, вариант 6, ЛР №14.
// Динамический буфер; реализовано правило трех: деструктор, копирование и присваивание.
class StringBuilder {
private:
    char* buffer;
    std::size_t length;
    std::size_t capacity;

    void reserve(std::size_t requiredCapacity) {
        if (requiredCapacity <= capacity) return;

        std::size_t newCapacity = (capacity == 0) ? 1 : capacity;
        while (newCapacity < requiredCapacity) newCapacity *= 2;

        char* newBuffer = new char[newCapacity + 1];
        if (buffer != nullptr) std::memcpy(newBuffer, buffer, length + 1);
        else newBuffer[0] = '\0';

        delete[] buffer;
        buffer = newBuffer;
        capacity = newCapacity;
    }

public:
    StringBuilder() : buffer(new char[1]), length(0), capacity(0) {
        buffer[0] = '\0';
        std::cout << "StringBuilder(): пустой объект создан\n";
    }

    explicit StringBuilder(const char* text)
        : buffer(nullptr), length(text == nullptr ? 0 : std::strlen(text)), capacity(length) {
        buffer = new char[capacity + 1];
        if (length > 0) std::memcpy(buffer, text, length);
        buffer[length] = '\0';
        std::cout << "StringBuilder(const char*): объект создан\n";
    }

    StringBuilder(const StringBuilder& other)
        : buffer(new char[other.capacity + 1]), length(other.length), capacity(other.capacity) {
        std::memcpy(buffer, other.buffer, length + 1);
        std::cout << "StringBuilder(const StringBuilder&): выполнена глубокая копия\n";
    }

    StringBuilder& operator=(const StringBuilder& other) {
        if (this == &other) return *this;
        char* newBuffer = new char[other.capacity + 1];
        std::memcpy(newBuffer, other.buffer, other.length + 1);
        delete[] buffer;
        buffer = newBuffer;
        length = other.length;
        capacity = other.capacity;
        std::cout << "operator=: выполнено глубокое присваивание\n";
        return *this;
    }

    ~StringBuilder() {
        std::cout << "~StringBuilder(): освобождение буфера длиной " << length << '\n';
        delete[] buffer;
    }

    void append(const char* text) {
        if (text == nullptr || *text == '\0') return;
        const std::string suffix(text); // Защита от изменения исходного буфера при перевыделении.
        reserve(length + suffix.size());
        std::memcpy(buffer + length, suffix.c_str(), suffix.size());
        length += suffix.size();
        buffer[length] = '\0';
    }

    std::string toString() const { return std::string(buffer); }

    void clear() {
        length = 0;
        buffer[0] = '\0';
    }

    std::size_t size() const { return length; }
    std::size_t getCapacity() const { return capacity; }
};

int main() {
    setlocale(LC_ALL, "RU");
    StringBuilder text("Object");
    text.append(" Oriented");
    text.append(" Programming");

    std::cout << "Исходная строка: " << text.toString() << '\n';
    std::cout << "Длина: " << text.size() << ", емкость: " << text.getCapacity() << '\n';

    StringBuilder copy = text; // Создается независимая глубокая копия.
    copy.append(" in C++");

    std::cout << "После изменения копии:\n";
    std::cout << "Оригинал: " << text.toString() << '\n';
    std::cout << "Копия: " << copy.toString() << '\n';

    text.clear();
    std::cout << "После clear() оригинал: '" << text.toString() << "'\n";
    std::cout << "Копия после очистки оригинала: " << copy.toString() << '\n';

    StringBuilder assigned;
    assigned = copy;
    std::cout << "После присваивания: " << assigned.toString() << '\n';
    return 0;
}
