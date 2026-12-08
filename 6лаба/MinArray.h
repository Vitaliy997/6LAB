#ifndef MINARRAY_H
#define MINARRAY_H

#include <cstring>
#include <iostream>
#include <stdexcept>

// ---------- Завдання 1 ----------
// Шаблонна функція: мінімальне значення елементів масиву.
// Для типу T потрібна лише операція "<".
template <typename T>
T minElement(const T* arr, int size) {
    if (arr == nullptr)
        throw std::invalid_argument("Масив не задано (нульовий вказівник)");
    if (size <= 0)
        throw std::invalid_argument("Розмір масиву має бути додатним");
    T minimum = arr[0];
    for (int i = 1; i < size; ++i)
        if (arr[i] < minimum) minimum = arr[i];
    return minimum;
}

// Явна спеціалізація для C-рядків: для const char* операція "<" порівнювала б
// адреси, а не вміст рядків, тому порівнюємо через strcmp.
template <>
inline const char* minElement<const char*>(const char* const* arr, int size) {
    if (arr == nullptr)
        throw std::invalid_argument("Масив не задано (нульовий вказівник)");
    if (size <= 0)
        throw std::invalid_argument("Розмір масиву має бути додатним");
    const char* minimum = arr[0];
    for (int i = 1; i < size; ++i)
        if (std::strcmp(arr[i], minimum) < 0) minimum = arr[i];
    return minimum;
}

// Допоміжна шаблонна функція: індекс мінімального елемента
template <typename T>
int indexOfMin(const T* arr, int size) {
    if (arr == nullptr)
        throw std::invalid_argument("Масив не задано (нульовий вказівник)");
    if (size <= 0)
        throw std::invalid_argument("Розмір масиву має бути додатним");
    int idx = 0;
    for (int i = 1; i < size; ++i)
        if (arr[i] < arr[idx]) idx = i;
    return idx;
}

// Допоміжна шаблонна функція виведення масиву
template <typename T>
void printArray(const T* arr, int size) {
    std::cout << "{";
    for (int i = 0; i < size; ++i)
        std::cout << (i ? ", " : "") << arr[i];
    std::cout << "}";
}

#endif
