#include <iostream>
#include <cstdlib>
#include <ctime>
#include <new>

int main() {
    setlocale(LC_ALL, "Russian");
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int size = 0;
    std::cout << "Введите размер массива: ";
    std::cin >> size;

    // Проверка корректности размера массива
    if (size <= 0) {
        std::cout << "Ошибка: размер массива должен быть положительным!" << std::endl;
        return 1;
    }

    // Выделяем динамическую память под массив из size элементов в куче
    int* arr = new (std::nothrow) int[size];

    // Проверяем успешность выделения памяти
    if (arr == nullptr) {
        std::cout << "Ошибка выделения динамической памяти!" << std::endl;
        return 1;
    }

    // Заполняем массив случайными числами от 0 до 99
    for (int i = 0; i < size; ++i) {
        arr[i] = std::rand() % 100;
    }

    std::cout << "Массив: ";
    int oddCount = 0;
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
        // Проверяем элемент на нечётность
        if (arr[i] % 2 != 0) {
            ++oddCount;
        }
    }
    std::cout << std::endl;

    std::cout << "Количество нечётных элементов: " << oddCount << std::endl;

    // Освобождаем память, выделенную под динамический массив
    delete[] arr;
    // Обнуляем указатель, чтобы избежать висячего указателя
    arr = nullptr;

    return 0;
}