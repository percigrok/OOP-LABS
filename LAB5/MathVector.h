#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <type_traits>

/**
 * @struct Accumulator
 * @brief Тип для накопления суммы. По умолчанию совпадает с T
 */
template <typename T>
struct Accumulator {
    using type = T;
};

/**
 * @struct Accumulator<double>
 * @brief Полная специализация для double: сумма считается в long double (точнее)
 */
template <>
struct Accumulator<double> {
    using type = long double;
};