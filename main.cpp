#include <functional>
#include <iostream>
#include <iterator>
#include <random>
#include <string>

#include "array_sort.h"
#include "quick_sort.h"

struct Student {
  std::string name;
  int score;
};

std::ostream& operator<<(std::ostream& output, const Student& student) {
  return output << student.name << " (" << student.score << ")";
}

template <class Range>
void print(const char* label, const Range& values) {
  std::cout << label;
  for (const auto& value : values) std::cout << value << "  ";
  std::cout << '\n';
}

int main() {
  std::cout << "Лабораторная работа 3. Быстрая сортировка\n\n";
  std::cout << "1. Целые числа: сортировка по возрастанию\n";
  int numbers[] = {9, -3, 5, 0, 9, 2, -8, 1};
  print("До:    ", numbers);
  lab::sort(std::begin(numbers), std::end(numbers), std::less<int>{});
  print("После: ", numbers);

  std::cout << "\n2. Те же числа: другой предикат, по убыванию\n";
  print("До:    ", numbers);
  lab::sort(std::begin(numbers), std::end(numbers), std::greater<int>{});
  print("После: ", numbers);

  std::cout << "\n3. Объекты: студенты по возрастанию балла\n";
  Student students[] = {{"Анна", 85}, {"Иван", 62}, {"Ольга", 94}};
  print("До:    ", students);
  lab::sort(
      std::begin(students), std::end(students),
      [](const Student& a, const Student& b) { return a.score < b.score; });
  print("После: ", students);

  std::cout << "\n4. Необязательная часть: динамический Array<int>\n";
  Array<int> dynamic;
  for (int value : {12, 4, -1, 8, 4, 0}) dynamic.insert(value);
  print("До:    ", dynamic);
  lab::sort(dynamic, std::less<int>{});
  print("После: ", dynamic);

  std::cout << "\n5. Перемешанный массив из 60 элементов\n";
  int large[60];
  for (int i = 0; i < 60; ++i) large[i] = i + 1;
  std::mt19937 generator(42);
  std::shuffle(std::begin(large), std::end(large), generator);
  print("До:    ", large);
  lab::sort(std::begin(large), std::end(large), std::less<int>{});
  print("После: ", large);
  std::cout << "\n6. QuickSort: диапазон больше порога вставок\n";
  int large_range[256];
  for (int i = 0; i < 256; ++i) large_range[i] = 256 - i;
  lab::sort(std::begin(large_range), std::end(large_range), std::less<int>{});
  std::cout << "256 элементов отсортированы: от " << large_range[0] << " до "
            << large_range[255] << '\n';
  std::cout << "\nОпора: медиана трёх; рекурсия по меньшей части.\n"
            << "Порог перехода к вставкам (элементов): " << lab::detail::insertion_threshold
            << ".\n";
}
