#include <iostream>

// Вывод массива с использованием константного указателя и арифметики указателей
void printArray(const int* arr, int size) {
    setlocale(LC_ALL, "RU");
    if (arr == nullptr || size <= 0) {
        std::cout << "Массив пуст или указатель равен nullptr." << std::endl;
        return;
    }
    // Обход массива через движущийся указатель (без индексации [])
    const int* end = arr + size;
    for (const int* ptr = arr; ptr < end; ++ptr) {
        std::cout << *ptr << " ";
    }
    std::cout << std::endl;
}

// Средний уровень (Вариант 6):
// Инвертирование (реверс) массива через два указателя
void reverseArray(int* arr, int size) {
    setlocale(LC_ALL, "RU");
    // Обязательная проверка на nullptr и корректность размера
    if (arr == nullptr || size <= 1) {
        return;
    }

    // Левый указатель ставим на начало, правый — на последний элемент
    int* left = arr;
    int* right = arr + (size - 1);

    // Сдвигаем указатели навстречу друг другу, пока left < right
    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        ++left;   // сдвиг на 1 элемент вправо (+ sizeof(int))
        --right;  // сдвиг на 1 элемент влево (- sizeof(int))
    }
}

// Вспомогательная функция, возвращающая указатель на максимальный элемент
int* findMax(int* arr, int size) {
    setlocale(LC_ALL, "RU");
    if (arr == nullptr || size <= 0) {
        return nullptr;
    }
    int* maxPtr = arr;
    for (int* ptr = arr + 1; ptr < arr + size; ++ptr) {
        if (*ptr > *maxPtr) {
            maxPtr = ptr;
        }
    }
    return maxPtr; // возврат указателя на элемент переданного массива (не локальной переменной!)
}

int main() {
    setlocale(LC_ALL, "RU");
    const int SIZE = 6;
    int arr[SIZE] = { 12, -5, 8, 24, 0, 17 };

    std::cout << "Исходный массив: ";
    printArray(arr, SIZE);

    // Разность указателей даёт количество элементов
    int* begin = arr;
    int* end = arr + SIZE;
    std::cout << "Количество элементов (end - begin): " << (end - begin) << std::endl;

    // Поиск максимума (возврат указателя из функции)
    int* maxPtr = findMax(arr, SIZE);
    if (maxPtr != nullptr) {
        std::cout << "Максимум: " << *maxPtr
            << " (индекс " << (maxPtr - arr) << ", адрес " << maxPtr << ")" << std::endl;
    }

    // Инвертирование массива через указатели
    reverseArray(arr, SIZE);

    std::cout << "Массив после reverseArray: ";
    printArray(arr, SIZE);

    // Проверка защиты от nullptr
    reverseArray(nullptr, 5);
    std::cout << "Проверка nullptr выполнена безопасно." << std::endl;

    return 0;
}
