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