#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <iomanip>
#include <algorithm>
#include <random>

// --- БЛОК 1: Функції формування, виведення та зчитування (Залишаються ітераційними) ---

int readArraySize() {
    int n;
    while (true) {
        std::cout << "Введіть розмір масиву n: ";
        if (std::cin >> n && n > 0) {
            return n;
        }
        else {
            std::cout << "Помилка! Розмір n повинен бути додатним цілим числом. Спробуйте ще раз.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void fillArray(std::vector<double>& arr, int n) {
    arr.resize(n);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> distrib(-10.0, 10.0);

    // Додаємо кілька нулів для тестування
    for (int i = 0; i < n; ++i) {
        if (i % 5 == 0 && i < n - 1 && i > 0) {
            arr[i] = 0.0;
        }
        else {
            arr[i] = distrib(gen);
        }
    }
}

void printArray(const std::vector<double>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << std::setw(8) << std::fixed << std::setprecision(2) << arr[i];
        if (i < arr.size() - 1) {
            std::cout << " | ";
        }
    }
    std::cout << "]\n";
}

// --- БЛОК 2: Функції обчислення (Завдання 1) ---

double findMinElementRecursive(const std::vector<double>& arr, int current_size) {
    // Базовий випадок: якщо залишився лише один елемент
    if (current_size == 1) {
        return arr[0];
    }

    // Крок рекурсії: Знайти мінімум у меншому масиві (без останнього елемента)
    double min_of_rest = findMinElementRecursive(arr, current_size - 1);

    // Порівняти знайдений мінімум з останнім елементом підмасиву
    double last_element = arr[current_size - 1];

    return std::min(min_of_rest, last_element);
}

// Обгортка для зовнішнього виклику
double findMinElement(const std::vector<double>& arr) {
    if (arr.empty()) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return findMinElementRecursive(arr, (int)arr.size());
}

int findFirstPositiveIndexRecursive(const std::vector<double>& arr, int index) {
    // Базовий випадок 1: Досягнуто кінця масиву
    if (index >= (int)arr.size()) {
        return -1;
    }
    // Базовий випадок 2: Знайдено додатний елемент
    if (arr[index] > 0.0) {
        return index;
    }
    // Крок рекурсії: Перехід до наступного елемента
    return findFirstPositiveIndexRecursive(arr, index + 1);
}

// Знаходження індексу останнього додатного (рекурсія від кінця)
int findLastPositiveIndexRecursive(const std::vector<double>& arr, int index) {
    // Базовий випадок 1: Досягнуто початку масиву
    if (index < 0) {
        return -1;
    }
    // Базовий випадок 2: Знайдено додатний елемент
    if (arr[index] > 0.0) {
        return index;
    }
    // Крок рекурсії: Перехід до попереднього елемента
    return findLastPositiveIndexRecursive(arr, index - 1);
}

// Обчислення суми між індексами (рекурсія)
double calculateSumRecursive(const std::vector<double>& arr, int start_idx, int end_idx) {
    // Базовий випадок: Якщо індекси перекриваються або збігаються, сумування закінчено
    if (start_idx >= end_idx) {
        return 0.0;
    }

    // Крок рекурсії: Додати поточний елемент і перейти до наступного
    return arr[start_idx] + calculateSumRecursive(arr, start_idx + 1, end_idx);
}

// Обгортка для Завдання 1.2
double calculateSumBetweenPositives(const std::vector<double>& arr) {
    int first_pos_idx = findFirstPositiveIndexRecursive(arr, 0);
    int last_pos_idx = findLastPositiveIndexRecursive(arr, (int)arr.size() - 1);

    // Перевірка умов
    if (first_pos_idx == -1 || last_pos_idx == -1 || first_pos_idx >= last_pos_idx - 1) {
        // Якщо немає елементів між першим і останнім додатними
        return 0.0;
    }

    // Сумуємо елементи від індексу (first_pos_idx + 1) до індексу (last_pos_idx - 1)
    // Функція calculateSumRecursive сумує елементи в діапазоні [start_idx, end_idx)
    return calculateSumRecursive(arr, first_pos_idx + 1, last_pos_idx);
}


void collectZerosRecursive(const std::vector<double>& source_arr, std::vector<double>& result_arr, int index) {
    // Базовий випадок: Пройдено весь масив
    if (index >= (int)source_arr.size()) {
        return;
    }

    // Перевірка і додавання
    if (std::abs(source_arr[index]) < std::numeric_limits<double>::epsilon()) {
        result_arr.push_back(source_arr[index]);
    }

    // Крок рекурсії: Перехід до наступного елемента
    collectZerosRecursive(source_arr, result_arr, index + 1);
}

void collectNonZerosRecursive(const std::vector<double>& source_arr, std::vector<double>& result_arr, int index) {
    // Базовий випадок: Пройдено весь масив
    if (index >= (int)source_arr.size()) {
        return;
    }

    // Перевірка і додавання
    if (std::abs(source_arr[index]) >= std::numeric_limits<double>::epsilon()) {
        result_arr.push_back(source_arr[index]);
    }

    // Крок рекурсії: Перехід до наступного елемента
    collectNonZerosRecursive(source_arr, result_arr, index + 1);
}

void rearrangeArray(std::vector<double>& arr) {
    if (arr.empty()) {
        return;
    }

    std::vector<double> result_arr;
    result_arr.reserve(arr.size());

    // 1. Рекурсивно збираємо всі нулі
    collectZerosRecursive(arr, result_arr, 0);

    // 2. Рекурсивно збираємо всі ненульові елементи
    collectNonZerosRecursive(arr, result_arr, 0);

    // Замінюємо вихідний масив новим
    arr = std::move(result_arr);
}


// --- ГОЛОВНА ФУНКЦІЯ ---

int main() {
    std::setlocale(LC_ALL, "uk_UA.UTF-8");

    std::cout << "=== РЕКУРСИВНИЙ СПОСІБ (С++) ===\n";
    int n = readArraySize();
    std::vector<double> dynamic_array;
    fillArray(dynamic_array, n);

    std::cout << "\n--- Початковий масив ---\n";
    printArray(dynamic_array);
    std::cout << "--------------------------\n";

    // Виконання завдань 1.1 та 1.2
    double min_element = findMinElement(dynamic_array);
    double sum_between_positives = calculateSumBetweenPositives(dynamic_array);

    std::cout << "\n--- Результати обчислень ---\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "1.1. Мінімальний елемент масиву (рекурсивно): " << min_element << "\n";
    std::cout << "1.2. Сума елементів між першим і останнім додатними (рекурсивно): " << sum_between_positives << "\n";

    // Виконання завдання 2
    rearrangeArray(dynamic_array);

    std::cout << "\n--- Модифікований масив (Нулі на початку) ---\n";
    printArray(dynamic_array);
    std::cout << "----------------------------------------------\n";

    return 0;
}