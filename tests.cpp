#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "array_sort.h"
#include "quick_sort.h"

void check(bool condition, int line) {
  if (!condition)
    throw std::runtime_error("Test failed at line " + std::to_string(line));
}
#define require(condition) check((condition), __LINE__)

struct Record {
  int key = 0;
  std::unique_ptr<int> identity;
  Record() = default;
  explicit Record(int value) : key(value), identity(new int(value)) {}
  Record(Record&&) = default;
  Record& operator=(Record&&) = default;
  Record(const Record&) = delete;
  Record& operator=(const Record&) = delete;
};
void test_permutations() {
  
  for (int size = 0; size <= 8; ++size) {
    std::vector<int> values(size);
    std::iota(values.begin(), values.end(), 0);
    do {
      auto actual = values;
      auto comp = std::less<int>{};
      lab::detail::quick_sort(actual.begin(), actual.end(), comp, 1);
      require(std::is_sorted(actual.begin(), actual.end()));
    } while (std::next_permutation(values.begin(), values.end()));
  }
}

void test_array_iterators() {
  static_assert(std::is_same_v<
                std::iterator_traits<Array<int>::Iterator>::iterator_category,
                std::random_access_iterator_tag>);

  
  Array<int> a;
  for (int v : {5, 2, 9, 1, 7}) a.insert(v);
  lab::sort_range(a.begin(), a.end(), std::less<int>{});
  require(a[0] == 1 && a[4] == 9);

  
  Array<int> b;
  for (int v : {99, 3, 1, 2, 88}) b.insert(v);
  lab::sort_range(b.begin() + 1, b.end() - 1, std::less<int>{});
  require(b[0] == 99 && b[1] == 1 && b[4] == 88);

  
  Array<int> c;
  for (int v : {4, 8, 1, 6}) c.insert(v);
  lab::sort_range(c.reverseIterator(), c.reverseIterator() + c.size(),
                  std::less<int>{});
  require(c[0] == 8 && c[3] == 1);

  
  std::sort(a.begin(), a.end(), std::greater<int>{});
  require(a[0] == 9);
}

void test_integer_patterns() {
  std::mt19937 random(42);
  for (int n = 0; n < 300; ++n) {
    for (int pattern = 0; pattern < 5; ++pattern) {
      std::vector<int> values(n);
      for (int i = 0; i < n; ++i) {
        if (pattern == 0) values[i] = i;
        if (pattern == 1) values[i] = n - i;
        if (pattern == 2) values[i] = 7;
        if (pattern == 3) values[i] = random() % 5;
        if (pattern == 4) values[i] = static_cast<int>(random());
      }
      for (bool descending : {false, true}) {
        auto actual = values;
        auto expected = values;
        auto comp = [descending](int a, int b) {
          return descending ? a > b : a < b;
        };
        std::sort(expected.begin(), expected.end(), comp);
        lab::sort(actual.data(), n ? actual.data() + n : actual.data(), comp);
        require(actual == expected);
      }
    }
  }
}

void test_empty_and_partial() {
  lab::sort<int>(nullptr, nullptr, std::less<int>{});
  int partial[] = {99, 3, 1, 2, 88};
  lab::sort(partial + 1, partial + 4, std::less<int>{});
  require(partial[0] == 99 && partial[4] == 88 && partial[1] == 1);
}

void test_move_only() {
  std::vector<Record> records(100);
  for (int i = 0; i < 100; ++i) records[i] = Record(99 - i);
  lab::sort(records.data(), records.data() + records.size(),
            [](const Record& a, const Record& b) { return a.key < b.key; });
  for (int i = 0; i < 100; ++i) {
    require(records[i].key == i && *records[i].identity == i);
  }
  Array<int> empty;
  lab::sort(empty, std::less<int>{});
}

void test_array_numbers() {
  std::mt19937 random(42);
  for (int size : {0, 1, 2, 31, 32, 33, 1000}) {
    Array<int> values;
    std::vector<int> expected;
    for (int i = 0; i < size; ++i) {
      int value = static_cast<int>(random() % 31);
      values.insert(value);
      expected.push_back(value);
    }
    lab::sort(values, std::less<int>{});
    std::sort(expected.begin(), expected.end());
    require(values.size() == size);
    for (int i = 0; i < size; ++i) require(values[i] == expected[i]);
    lab::sort(values, std::greater<int>{});
    std::reverse(expected.begin(), expected.end());
    for (int i = 0; i < size; ++i) require(values[i] == expected[i]);
  }
}

void test_array_strings() {
  Array<std::string> words;
  for (int i = 0; i < 100; ++i) words.insert(std::to_string(99 - i));
  lab::sort(words, std::less<std::string>{});
  for (int i = 1; i < words.size(); ++i) {
    require(words[i - 1] <= words[i]);
  }
}

void test_large_ranges() {
  for (bool reverse : {false, true}) {
    std::vector<int> big(100000);
    std::iota(big.begin(), big.end(), 0);
    if (reverse) std::reverse(big.begin(), big.end());
    lab::sort(big.data(), big.data() + big.size(), std::less<int>{});
    require(std::is_sorted(big.begin(), big.end()));
  }
}

void test_function_pointer() {
  int function_values[] = {3, 1, 2};
  bool (*predicate)(const int&, const int&) = [](const int& a, const int& b) {
    return a < b;
  };
  lab::sort(function_values, function_values + 3, predicate);
  require(std::is_sorted(function_values, function_values + 3));
}

struct TestCase {
  const char* name;
  void (*run)();
};

int main() {
  const TestCase tests[] = {
      {"permutations", test_permutations},
      {"array_iterators", test_array_iterators},
      {"integer_patterns", test_integer_patterns},
      {"empty_and_partial", test_empty_and_partial},
      {"move_only", test_move_only},
      {"array_numbers", test_array_numbers},
      {"array_strings", test_array_strings},
      {"large_ranges", test_large_ranges},
      {"function_pointer", test_function_pointer},
  };
  int failed = 0;
  for (const auto& test : tests) {
    try {
      test.run();
      std::cout << "[PASS] " << test.name << '\n';
    } catch (const std::exception& error) {
      ++failed;
      std::cerr << "[FAIL] " << test.name << ": " << error.what() << '\n';
    } catch (...) {
      ++failed;
      std::cerr << "[FAIL] " << test.name << ": unknown error\n";
    }
  }
  std::cout << "Failed: " << failed << '\n';
  return failed == 0 ? 0 : 1;
}
