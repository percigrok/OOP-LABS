#include <clocale>
#include <fstream>
#include <iostream>

#include "MathVector.h"

const int COUNT = 10;

/**
 * @brief Читает COUNT векторов из файла, по 3 числа в строке
 */
int loadVectors(const char* fileName, MathVector<double, 3> vectors[]) {
    std::ifstream in(fileName);
    if (!in) {
        std::cout << "Не удалось открыть файл " << fileName << "\n";
        return 0;
    }
    int n = 0;
    double x, y, z;
    while (n < COUNT && in >> x >> y >> z) {
        vectors[n].pushBack(x);
        vectors[n].pushBack(y);
        vectors[n].pushBack(z);
        n++;
    }
    return n;
}

int main() {
    setlocale(LC_ALL, ".UTF-8");

    std::cout << "=== 1. Загрузка из файла: MathVector<double, 3> ===\n";
    MathVector<double, 3> vectors[COUNT];
    int n = loadVectors("vectors.txt", vectors);
    std::cout << "Загружено векторов: " << n << "\n";
    for (int i = 0; i < n; i++) {
        std::cout << "v" << i << " = ";
        printVector(vectors[i]);
    }
    std::cout << "Байт, выделено double-векторами: "
              << MathVector<double, 3>::getTotalBytes() << "\n\n";

    std::cout << "=== 2. Сложение, вычитание, скалярное произведение ===\n";
    MathVector<double, 3> a = vectors[0];
    MathVector<double, 3> b = vectors[1];
    std::cout << "a + b = ";
    printVector(a + b);
    std::cout << "a - b = ";
    printVector(a - b);
    std::cout << "a . b = ";
    printValue(static_cast<double>(a.dot(b)));
    std::cout << "\n\n";

    std::cout << "=== 3. Вектор int, нетиповой параметр 5, рост буфера ===\n";
    MathVector<int, 5> ints;
    for (int i = 1; i <= 7; i++) {
        ints.pushBack(i * 10);
    }
    printVector(ints);
    debugInfo(ints);
    std::cout << "Байт, выделено int-векторами: "
              << MathVector<int, 5>::getTotalBytes() << "\n\n";

    std::cout << "=== 4. Специализация printValue ===\n";
    printValue(3.14159);
    std::cout << "  (double, явная специализация: 2 знака)\n";
    printValue(42);
    std::cout << "  (int, общая версия)\n\n";

    std::cout << "=== 5. Ограничение типов ===\n";
    // MathVector<std::string, 3> bad;   // ОШИБКА компиляции: static_assert, T не арифметический
    std::cout << "Строка с MathVector<std::string, 3> закомментирована: "
              << "компилятор выдаст static_assert\n\n";

    std::cout << "=== 6. Конец ===\n";
    std::cout << "Байт double-векторов в конце: "
              << MathVector<double, 3>::getTotalBytes() << "\n";
    return 0;
}
