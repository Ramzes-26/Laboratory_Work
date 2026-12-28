#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

// Повышенный уровень, вариант 6, ЛР №13.
// Коэффициенты хранятся в динамическом массиве в порядке возрастания степеней x.
class Polynomial {
private:
    double* coefficients;
    int count;

public:
    Polynomial() : coefficients(new double[1] {0.0}), count(1) {}

    Polynomial(const double* values, int size) : coefficients(nullptr), count(size > 0 ? size : 1) {
        if (size > 0 && values == nullptr)
            throw std::invalid_argument("Массив коэффициентов не задан");

        coefficients = new double[count];
        if (size > 0) {
            for (int i = 0; i < count; ++i) coefficients[i] = values[i];
        }
        else {
            coefficients[0] = 0.0;
        }
    }

    // Конструктор копирования выполняет глубокое копирование массива.
    Polynomial(const Polynomial& other)
        : coefficients(new double[other.count]), count(other.count) {
        for (int i = 0; i < count; ++i) coefficients[i] = other.coefficients[i];
    }

    // Оператор присваивания также копирует содержимое, а не адрес указателя.
    Polynomial& operator=(const Polynomial& other) {
        if (this == &other) return *this;
        double* newData = new double[other.count];
        for (int i = 0; i < other.count; ++i) newData[i] = other.coefficients[i];
        delete[] coefficients;
        coefficients = newData;
        count = other.count;
        return *this;
    }

    ~Polynomial() { delete[] coefficients; }

    double evaluate(double x) const {
        double result = 0.0;
        for (int i = count - 1; i >= 0; --i)
            result = result * x + coefficients[i];
        return result;
    }

    Polynomial add(const Polynomial& other) const {
        const int resultCount = (count > other.count) ? count : other.count;
        std::vector<double> resultValues(static_cast<std::size_t>(resultCount), 0.0);
        for (int i = 0; i < resultCount; ++i) {
            const double a = (i < count) ? coefficients[i] : 0.0;
            const double b = (i < other.count) ? other.coefficients[i] : 0.0;
            resultValues[static_cast<std::size_t>(i)] = a + b;
        }
        return Polynomial(resultValues.data(), resultCount);
    }

    Polynomial multiply(const Polynomial& other) const {
        const int resultCount = count + other.count - 1;
        std::vector<double> resultValues(static_cast<std::size_t>(resultCount), 0.0);
        for (int i = 0; i < count; ++i)
            for (int j = 0; j < other.count; ++j)
                resultValues[static_cast<std::size_t>(i + j)] += coefficients[i] * other.coefficients[j];
        return Polynomial(resultValues.data(), resultCount);
    }

    Polynomial derivative() const {
        if (count == 1) return Polynomial();
        const int resultCount = count - 1;
        std::vector<double> resultValues(static_cast<std::size_t>(resultCount));
        for (int i = 1; i < count; ++i)
            resultValues[static_cast<std::size_t>(i - 1)] = coefficients[i] * i;
        return Polynomial(resultValues.data(), resultCount);
    }

    void print() const {
        bool printed = false;
        for (int power = count - 1; power >= 0; --power) {
            const double c = coefficients[power];
            if (std::abs(c) < 1e-12) continue;

            if (printed) std::cout << (c >= 0 ? " + " : " - ");
            else if (c < 0) std::cout << "-";

            const double magnitude = std::abs(c);
            if (!(std::abs(magnitude - 1.0) < 1e-12 && power > 0))
                std::cout << magnitude;
            if (power == 1) std::cout << "x";
            else if (power > 1) std::cout << "x^" << power;
            printed = true;
        }
        if (!printed) std::cout << "0";
        std::cout << '\n';
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    const double a[] = { 1.0, 2.0, 1.0 };  // P(x) = x^2 + 2x + 1.
    const double b[] = { -1.0, 1.0 };     // Q(x) = x - 1.
    Polynomial p(a, 3);
    Polynomial q(b, 2);

    std::cout << "P(x) = "; p.print();
    std::cout << "Q(x) = "; q.print();
    std::cout << "P(2) = " << p.evaluate(2.0) << '\n';

    Polynomial sum = p.add(q);
    Polynomial product = p.multiply(q);
    Polynomial deriv = p.derivative();

    std::cout << "P(x) + Q(x) = "; sum.print();
    std::cout << "P(x) * Q(x) = "; product.print();
    std::cout << "P'(x) = "; deriv.print();

    // Проверка глубокого копирования и оператора присваивания.
    Polynomial copied = p;
    Polynomial assigned;
    assigned = q;
    std::cout << "Копия P(x) = "; copied.print();
    std::cout << "Присвоенный Q(x) = "; assigned.print();
    return 0;
}
