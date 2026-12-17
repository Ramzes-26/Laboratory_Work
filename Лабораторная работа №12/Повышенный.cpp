#include <iostream>
#include <cstring>
#include <new>

// Функция освобождения динамического массива C-строк
void freeStringArray(char**& strings, int count) {
    if (strings == nullptr) {
        return;
    }
    // Сначала освобождаем каждую отдельную строку
    for (int i = 0; i < count; ++i) {
        delete[] strings[i];
        strings[i] = nullptr;
    }
    // Затем освобождаем сам массив указателей
    delete[] strings;
    strings = nullptr;
}

// Сортировка строк по алфавиту (пузырьком с использованием std::strcmp)
void sortStringsAlphabetically(char** strings, int count) {
    if (strings == nullptr || count <= 1) {
        return;
    }
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (std::strcmp(strings[j], strings[j + 1]) > 0) {
                char* temp = strings[j];
                strings[j] = strings[j + 1];
                strings[j + 1] = temp;
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    const int MAX_LEN = 100;
    int count = 0;

    std::cout << "Введите количество строк: ";
    std::cin >> count;

    if (count <= 0) {
        std::cout << "Ошибка: количество строк должно быть положительным!" << std::endl;
        return 1;
    }

    // Выделяем память под массив указателей на строки
    char** strings = new (std::nothrow) char* [count];
    if (strings == nullptr) {
        std::cout << "Ошибка выделения памяти под массив строк!" << std::endl;
        return 1;
    }

    // Инициализируем указатели nullptr для безопасного освобождения при ошибке
    for (int i = 0; i < count; ++i) {
        strings[i] = nullptr;
    }

    char buffer[MAX_LEN];
    std::cin.ignore(); // Очищаем символ переноса строки после std::cin >> count

    for (int i = 0; i < count; ++i) {
        std::cout << "Введите строку " << (i + 1) << ": ";
        std::cin.getline(buffer, MAX_LEN);

        size_t len = std::strlen(buffer);
        // Выделяем память под конкретную строку с учётом нуль-терминатора '\0'
        strings[i] = new (std::nothrow) char[len + 1];
        if (strings[i] == nullptr) {
            std::cout << "Ошибка выделения памяти для строки " << (i + 1) << "!" << std::endl;
            freeStringArray(strings, count);
            return 1;
        }
        std::strcpy(strings[i], buffer);
    }

    sortStringsAlphabetically(strings, count);

    std::cout << "\nСтроки, отсортированные по алфавиту:" << std::endl;
    for (int i = 0; i < count; ++i) {
        std::cout << (i + 1) << ". " << strings[i] << std::endl;
    }

    // Корректное освобождение памяти в обратном порядке
    freeStringArray(strings, count);

    return 0;
}