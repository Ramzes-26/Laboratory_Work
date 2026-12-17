#include <iostream>
#include <new>

// Функция расширения массива с сохранением элементов и сдвигом вправо на 1 позицию
bool prependElement(int*& arr, int& size, int newValue) {
    if (size < 0) {
        return false;
    }

    // Выделяем новый блок памяти на 1 элемент больше
    int* newArr = new (std::nothrow) int[size + 1];
    if (newArr == nullptr) {
        return false;
    }

    // Записываем новый элемент в начало (индекс 0)
    newArr[0] = newValue;

    // Сдвигаем старые элементы вправо
    for (int i = 0; i < size; ++i) {
        newArr[i + 1] = arr[i];
    }

    // Освобождаем старый динамический массив (если он существовал)
    if (arr != nullptr) {
        delete[] arr;
    }

    // Перенаправляем указатель на новый массив и обновляем размер
    arr = newArr;
    ++size;

    return true;
}

void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) {
        std::cout << "[пусто]" << std::endl;
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int size = 0;
    std::cout << "Введите начальный размер массива: ";
    std::cin >> size;

    if (size <= 0) {
        std::cout << "Ошибка: размер массива должен быть положительным!" << std::endl;
        return 1;
    }

    // Выделяем память под начальный массив
    int* arr = new (std::nothrow) int[size];
    if (arr == nullptr) {
        std::cout << "Ошибка выделения памяти!" << std::endl;
        return 1;
    }

    std::cout << "Введите элементы массива: ";
    for (int i = 0; i < size; ++i) {
        std::cin >> arr[i];
    }

    int valueToAdd = 0;
    std::cout << "Введите элемент для добавления в начало: ";
    std::cin >> valueToAdd;

    std::cout << "Исходный массив: ";
    printArray(arr, size);

    if (!prependElement(arr, size, valueToAdd)) {
        std::cout << "Ошибка при добавлении элемента!" << std::endl;
        delete[] arr;
        arr = nullptr;
        return 1;
    }

    std::cout << "Массив после добавления в начало: ";
    printArray(arr, size);

    // Освобождаем память и обнуляем указатель
    delete[] arr;
    arr = nullptr;

    return 0;
}