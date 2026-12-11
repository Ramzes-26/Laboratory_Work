#include <iostream>

// Функция для демонстрации указателя на функцию: квадрат числа
int squareOp(int x) {
    return x * x;
}

// Функция для демонстрации указателя на функцию: удвоение числа
int doubleOp(int x) {
    return x * 2;
}

// Повышенный уровень (Вариант 6):
// Создание динамического массива заданного размера и возврат через int**
void createDynamicArray(int** arr, int size) {
    if (arr == nullptr || size <= 0) {
        if (arr != nullptr) {
            *arr = nullptr;
        }
        return;
    }

    // Выделяем память в куче и записываем адрес в указатель вызывающего кода
    *arr = new int[size];

    // Заполняем массив с использованием арифметики указателей: *(*arr + i)
    for (int i = 0; i < size; ++i) {
        *(*arr + i) = (i + 1) * 10;
    }
}

// Преобразование элементов массива с помощью указателя на функцию
void transformArray(int* const arr, int size, int (*operation)(int)) {
    if (arr == nullptr || operation == nullptr || size <= 0) {
        return;
    }
    for (int* ptr = arr; ptr < arr + size; ++ptr) {
        *ptr = operation(*ptr);
    }
}

// Вывод массива через указатель на константу (защита данных от изменения)
void printConstArray(const int* arr, int size) {
    setlocale(LC_ALL, "RU");
    if (arr == nullptr || size <= 0) {
        std::cout << "Массив не инициализирован (nullptr)." << std::endl;
        return;
    }
    for (int i = 0; i < size; ++i) {
        // Демонстрация эквивалентности arr[i] и *(arr + i)
        std::cout << *(arr + i) << " ";
    }
    std::cout << std::endl;
}

// Безопасное освобождение памяти и предотвращение висячего указателя
void destroyDynamicArray(int** arr) {
    if (arr != nullptr && *arr != nullptr) {
        delete[] * arr;
        *arr = nullptr; // обнуляем указатель, чтобы не стал висячим
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    int size = 5;
    int* dynArr = nullptr; // обязательная инициализация

    // 1. Создание динамического массива через int**
    createDynamicArray(&dynArr, size);

    // Демонстрация указателя на указатель
    int** ppArr = &dynArr;
    std::cout << "Адрес переменной dynArr (&dynArr): " << ppArr << std::endl;
    std::cout << "Адрес выделенной памяти (dynArr):   " << *ppArr << std::endl;

    std::cout << "Созданный динамический массив: ";
    printConstArray(dynArr, size);

    // 2. Демонстрация связи arr[i] и *(arr + i) + разность указателей
    const int* beginPtr = dynArr;
    const int* endPtr = dynArr + size;
    std::cout << "Элементов (endPtr - beginPtr): " << (endPtr - beginPtr) << std::endl;
    std::cout << "Проверка dynArr[2] == *(dynArr + 2): "
        << dynArr[2] << " == " << *(dynArr + 2) << std::endl;

    // 3. Применение указателя на функцию (doubleOp, затем squareOp)
    int (*opPtr)(int) = doubleOp;
    transformArray(dynArr, size, opPtr);
    std::cout << "После doubleOp через указатель на функцию: ";
    printConstArray(dynArr, size);

    opPtr = squareOp;
    transformArray(dynArr, 3, opPtr); // возведём в квадрат первые 3 элемента
    std::cout << "После squareOp для первых 3 элементов:    ";
    printConstArray(dynArr, size);

    // 4. Безопасное освобождение памяти (предотвращение висячих указателей)
    destroyDynamicArray(&dynArr);
    std::cout << "После delete[] dynArr == nullptr: "
        << (dynArr == nullptr ? "да (безопасно)" : "нет") << std::endl;

    return 0;
}
