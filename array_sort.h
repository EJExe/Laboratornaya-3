#pragma once
#include "Array.h"
#include "quick_sort.h"

namespace lab {

template <class T, class Compare>
void sort(Array<T>& values, Compare comp) {
  sort_range(values.begin(), values.end(), std::move(comp));
}
}  
