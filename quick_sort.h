#pragma once
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <utility>

namespace lab {
namespace detail {
inline constexpr std::ptrdiff_t insertion_threshold = 32;


template <class T>
void move_exchange(T& a, T& b) {
  if (&a == &b) return;
  T temporary = std::move(a);
  a = std::move(b);
  b = std::move(temporary);
}

template <class Iterator, class Compare>
Iterator median(Iterator a, Iterator b, Iterator c, Compare& comp) {
  if (comp(*a, *b)) {
    if (comp(*b, *c)) return b;
    return comp(*a, *c) ? c : a;
  }
  if (comp(*a, *c)) return a;
  return comp(*b, *c) ? c : b;
}

template <class Iterator, class Compare>
void insertion_sort(Iterator first, Iterator last, Compare& comp) {
  if (first == last) return;
  for (auto current = first + 1; current != last; ++current) {
    auto value = std::move(*current);
    auto position = current;
    while (position != first && comp(value, *(position - 1))) {
      *position = std::move(*(position - 1));
      --position;
    }
    *position = std::move(value);
  }
}



template <class Iterator, class Compare>
Iterator partition(Iterator first, Iterator last, Compare& comp) {
  auto pivot = last - 1;
  auto selected = median(first, first + (last - first) / 2, pivot, comp);
  if (selected != pivot) move_exchange(*selected, *pivot);
  auto left = first;
  auto right = pivot;
  while (true) {
    while (left != pivot && comp(*left, *pivot)) ++left;
    while (right != left && comp(*pivot, *(right - 1))) --right;
    if (left == right) break;
    --right;
    if (left == right) break;
    move_exchange(*left, *right);
    ++left;
  }
  if (left != pivot) move_exchange(*left, *pivot);
  return left;
}

template <class Iterator, class Compare>
void quick_sort(Iterator first, Iterator last, Compare& comp,
                std::ptrdiff_t threshold) {
  while (first != last && last - first > 1) {
    if (last - first <= threshold) {
      insertion_sort(first, last, comp);
      return;
    }
    auto pivot = detail::partition(first, last, comp);
    auto after = pivot + 1;
    if (pivot - first < last - after) {
      quick_sort(first, pivot, comp, threshold);
      first = after;
    } else {
      quick_sort(after, last, comp, threshold);
      last = pivot;
    }
  }
}
}  


template <class Iterator, class Compare>
void sort_range(Iterator first, Iterator last, Compare comp) {
  detail::quick_sort(first, last, comp, detail::insertion_threshold);
}

template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
  sort_range(first, last, std::move(comp));
}
}  
