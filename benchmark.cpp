#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "quick_sort.h"

using Clock = std::chrono::steady_clock;
constexpr int kBatches = 9;
constexpr int kSamples = 2000;

template <class T>
double measure(const std::vector<std::vector<T>>& source, bool quick) {
  auto values = source;
  auto comp = std::less<T>{};
  auto start = Clock::now();
  for (auto& row : values) {
    if (quick) {
      lab::detail::quick_sort(row.data(), row.data() + row.size(), comp, 1);
    } else {
      lab::detail::insertion_sort(row.data(), row.data() + row.size(), comp);
    }
  }
  auto stop = Clock::now();
  for (const auto& row : values) {
    if (!std::is_sorted(row.begin(), row.end())) {
      throw std::runtime_error("Invalid sorted result");
    }
  }
  return std::chrono::duration<double, std::nano>(stop - start).count() /
         kSamples;
}

void generate(int& value, std::mt19937& random) {
  value = static_cast<int>(random());
}

void generate(std::string& value, std::mt19937& random) {
  value.resize(48);
  for (char& letter : value) {
    letter = static_cast<char>('a' + random() % 26);
  }
}

template <class T>
void run_measurements() {
  std::mt19937 random(42);
  std::cout << "size,quick_ns,insertion_ns\n";
  for (int size = 1; size <= 100; ++size) {
    std::vector<double> quick;
    std::vector<double> insertion;
    for (int batch = 0; batch < kBatches; ++batch) {
      std::vector<std::vector<T>> source(kSamples);
      for (auto& row : source) {
        row.resize(size);
        for (auto& value : row) generate(value, random);
      }

      if (batch % 2 == 0) {
        quick.push_back(measure(source, true));
        insertion.push_back(measure(source, false));
      } else {
        insertion.push_back(measure(source, false));
        quick.push_back(measure(source, true));
      }
    }
    std::sort(quick.begin(), quick.end());
    std::sort(insertion.begin(), insertion.end());
    std::cout << size << ',' << quick[kBatches / 2] << ','
              << insertion[kBatches / 2] << '\n';
  }
}

template <class T>
void compare_thresholds(const char* type, int size) {
  std::mt19937 random(42);
  std::vector<int> thresholds = {4, 8, 12, 16, 20, 24, 28, 32, 36,
                                 40, 48, 56, 64, 80, 96, 128, 196};
  for (int batch = 0; batch <= 31; ++batch) {
    std::vector<T> source(size);
    for (auto& value : source) generate(value, random);
    auto expected = source;
    std::sort(expected.begin(), expected.end());
    std::shuffle(thresholds.begin(), thresholds.end(), random);
    for (int threshold : thresholds) {
      auto values = source;
      auto comp = std::less<T>{};
      auto start = Clock::now();
      lab::detail::quick_sort(values.data(), values.data() + size, comp,
                              threshold);
      auto stop = Clock::now();
      if (values != expected) throw std::runtime_error("Invalid result");
      if (batch == 0) continue;
      double ms = std::chrono::duration<double, std::milli>(stop - start).count();
      std::cout << type << ',' << size << ',' << batch << ',' << threshold
                << ',' << ms << '\n';
    }
  }
}

int main(int argc, char* argv[]) {
  if (argc > 1 && std::string(argv[1]) == "thresholds") {
    std::cout << "type,size,batch,threshold,ms\n";
    for (int size : {10000, 100000}) {
      compare_thresholds<int>("int", size);
      compare_thresholds<std::string>("string", size);
    }
    return 0;
  }
  if (argc > 1 && std::string(argv[1]) == "strings") {
    run_measurements<std::string>();
  } else {
    run_measurements<int>();
  }
}
