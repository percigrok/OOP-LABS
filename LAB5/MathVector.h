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

/**
 * @class MathVector
 * @brief Динамический массив координат
 * @tparam T Тип элементов (только арифметические)
 * @tparam InitialCapacity Нетиповой параметр: начальный размер буфера
 */
template <typename T, std::size_t InitialCapacity>
class MathVector {
    static_assert(std::is_arithmetic<T>::value, "MathVector: T должен быть арифметическим типом");
    static_assert(InitialCapacity > 0, "MathVector: InitialCapacity должен быть больше 0");

    using Acc = typename Accumulator<T>::type;

    T* data;                         ///< Динамический буфер
    std::size_t size;                ///< Сколько элементов сейчас
    std::size_t capacity;            ///< Размер буфера
    static std::size_t totalBytes;   ///< Байты, выделенные всеми векторами типа T

    /** @brief Удвоить буфер, сохранив элементы */
    void grow() {
        std::size_t newCapacity = capacity * 2;
        T* fresh = new T[newCapacity];
        for (std::size_t i = 0; i < size; i++) {
            fresh[i] = data[i];
        }
        totalBytes -= capacity * sizeof(T);
        delete[] data;
        data = fresh;
        capacity = newCapacity;
        totalBytes += capacity * sizeof(T);
    }

    /** @brief Дружественная шаблонная функция: видит приватные поля */
    template <typename U, std::size_t C2>
    friend void debugInfo(const MathVector<U, C2>& v);

public:
    /** @brief Конструктор по умолчанию: буфер InitialCapacity */
    MathVector() : data(new T[InitialCapacity]), size(0), capacity(InitialCapacity) {
        totalBytes += capacity * sizeof(T);
    }

    /** @brief Копирующий конструктор (глубокое копирование буфера) */
    MathVector(const MathVector& other)
        : data(new T[other.capacity]), size(other.size), capacity(other.capacity) {
        for (std::size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        totalBytes += capacity * sizeof(T);
    }

    /** @brief Оператор присваивания (глубокое копирование буфера) */
    MathVector& operator=(const MathVector& other) {
        if (this != &other) {
            T* fresh = new T[other.capacity];
            for (std::size_t i = 0; i < other.size; i++) {
                fresh[i] = other.data[i];
            }
            totalBytes -= capacity * sizeof(T);
            delete[] data;
            data = fresh;
            size = other.size;
            capacity = other.capacity;
            totalBytes += capacity * sizeof(T);
        }
        return *this;
    }

    /** @brief Деструктор освобождает буфер */
    ~MathVector() {
        totalBytes -= capacity * sizeof(T);
        delete[] data;
    }

     /** @brief Добавить элемент в конец */
    void pushBack(T value) {
        if (size == capacity) {
            grow();
        }
        data[size++] = value;
    }

    std::size_t getSize() const {
        return size;
    }

    T get(std::size_t i) const {
        return data[i];
    }

    /** @brief Сложение векторов покомпонентно */
    MathVector operator+(const MathVector& other) const {
        if (size != other.size) {
            std::cout << "Ошибка: размеры векторов не совпадают\n";
            return *this;
        }
        MathVector result;
        for (std::size_t i = 0; i < size; i++) {
            result.pushBack(data[i] + other.data[i]);
        }
        return result;
    }

     /** @brief Вычитание векторов покомпонентно */
    MathVector operator-(const MathVector& other) const {
        if (size != other.size) {
            std::cout << "Ошибка: размеры векторов не совпадают\n";
            return *this;
        }
        MathVector result;
        for (std::size_t i = 0; i < size; i++) {
            result.pushBack(data[i] - other.data[i]);
        }
        return result;
    }

    /** @brief Скалярное произведение */
    Acc dot(const MathVector& other) const {
        Acc sum = 0;
        if (size != other.size) {
            std::cout << "Ошибка: размеры векторов не совпадают\n";
            return sum;
        }
        for (std::size_t i = 0; i < size; i++) {
            sum += static_cast<Acc>(data[i]) * other.data[i];
        }
        return sum;
    }

    /** @brief Сколько байт выделено всеми векторами типа T */
    static std::size_t getTotalBytes() {
        return totalBytes;
    }
};

template <typename T, std::size_t InitialCapacity>
std::size_t MathVector<T, InitialCapacity>::totalBytes = 0;

/**
 * @brief Дружественная шаблонная функция: печатает служебные данные
 */
template <typename U, std::size_t C>
void debugInfo(const MathVector<U, C>& v) {
    std::cout << "размер: " << v.size << ", ёмкость: " << v.capacity
              << ", байт: " << v.capacity * sizeof(U) << "\n";
}

/**
 * @brief Общая печать значения
 */
template <typename T>
void printValue(const T& value) {
    std::cout << value;
}

/**
 * @brief Явная специализация printValue для double: два знака после запятой
 */
template <>
inline void printValue<double>(const double& value) {
    std::cout << std::fixed << std::setprecision(2) << value
              << std::defaultfloat << std::setprecision(6);
}

/**
 * @brief Печать вектора в скобках
 */
template <typename T, std::size_t C>
void printVector(const MathVector<T, C>& v) {
    std::cout << "(";
    for (std::size_t i = 0; i < v.getSize(); i++) {
        printValue(v.get(i));
        if (i + 1 < v.getSize()) {
            std::cout << ", ";
        }
    }
    std::cout << ")\n";
}

#endif // MATH_VECTOR_H