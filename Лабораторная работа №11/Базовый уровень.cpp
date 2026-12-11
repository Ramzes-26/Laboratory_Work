#include <iostream>

// Базовый уровень (Вариант 6):
// Функция изменяет знак переменной на противоположный через указатель.
void negate(int* ptr) {
    setlocale(LC_ALL, "RU");
    // Проверка указателя на nullptr перед разыменованием
    if (ptr == nullptr) {
        std::cout << "Ошибка: передан нулевой указатель (nullptr)!" << std::endl;
        return;
    }
    // Разыменование (*ptr) для чтения текущего значения и записи нового
    *ptr = -(*ptr);
}

int main() {
    setlocale(LC_ALL, "RU");
    int number = 0;

    std::cout << "Введите целое число: ";
    if (!(std::cin >> number)) {
        return 1;
    }

    // Оператор & возвращает адрес переменной в памяти
    int* ptr = &number;

    std::cout << "До вызова negate:" << std::endl;
    std::cout << "  Значение number = " << number << std::endl;
    std::cout << "  Адрес &number   = " << &number << std::endl;
    std::cout << "  Значение ptr    = " << ptr << std::endl;
    std::cout << "  Значение *ptr   = " << *ptr << std::endl;

    // Передаём указатель (адрес переменной) в функцию
    negate(ptr);

    std::cout << "После вызова negate:" << std::endl;
    std::cout << "  Значение number = " << number << std::endl;
    std::cout << "  Значение *ptr   = " << *ptr << std::endl;

    return 0;
}
