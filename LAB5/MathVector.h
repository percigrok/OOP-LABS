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