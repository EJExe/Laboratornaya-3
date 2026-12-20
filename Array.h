#ifndef LAB3_ARRAY_H
#define LAB3_ARRAY_H
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iterator>
#include <memory>
#include <new>
#include <utility>

template <typename T>
class Array final {
  static constexpr int DEFAULT_CAPACITY = 8;
  static constexpr double GROWTH_FACTOR = 1.6;
  T* data_ = nullptr;
  int size_ = 0;
  int capacity_ = 0;

  static T* allocate(int n) {
    void* p = std::malloc(sizeof(T) * static_cast<std::size_t>(n));
    if (!p) throw std::bad_alloc();
    return static_cast<T*>(p);
  }

  static void destroy(T* p, int n) {
    for (int i = 0; i < n; ++i) p[i].~T();
    std::free(p);
  }

  int nextCapacity() const {
    int n = static_cast<int>(std::ceil(capacity_ * GROWTH_FACTOR));
    return n > capacity_ ? n : capacity_ + 1;
  }
  void reallocate(int n) {
    T* fresh = allocate(n);
    int copied = 0;
    try {
      for (; copied < size_; ++copied) {
        new (fresh + copied) T(std::move_if_noexcept(data_[copied]));
      }
    } catch (...) {
      destroy(fresh, copied);
      throw;
    }
    destroy(data_, size_);
    data_ = fresh;
    capacity_ = n;
  }
  void checkIndex([[maybe_unused]] int index) const {
    assert(index >= 0 && index < size_);
  }

 public:
  class Iterator {
    Array* array_ = nullptr;
    int index_ = 0;
    int step_ = 1;
    Iterator(Array* array, int index, int step)
        : array_(array), index_(index), step_(step) {}
    friend class Array;

   public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;
    Iterator() = default;
    reference get() const { return (*array_)[index_]; }
    reference operator*() const { return get(); }
    pointer operator->() const { return std::addressof(get()); }
    reference operator[](difference_type n) const { return *(*this + n); }
    void next() { index_ += step_; }
    bool hasNext() const {
      return step_ > 0 ? index_ < array_->size_ : index_ >= 0;
    }
    void set(const T& value) { (*array_)[index_] = value; }
    Iterator& operator++() {
      next();
      return *this;
    }
    Iterator operator++(int) {
      auto old = *this;
      next();
      return old;
    }
    Iterator& operator--() {
      index_ -= step_;
      return *this;
    }
    Iterator operator--(int) {
      auto old = *this;
      --*this;
      return old;
    }
    Iterator& operator+=(difference_type n) {
      index_ += static_cast<int>(n) * step_;
      return *this;
    }
    Iterator& operator-=(difference_type n) { return *this += -n; }
    friend Iterator operator+(Iterator it, difference_type n) {
      return it += n;
    }
    friend Iterator operator+(difference_type n, Iterator it) {
      return it += n;
    }
    friend Iterator operator-(Iterator it, difference_type n) {
      return it -= n;
    }
    friend difference_type operator-(Iterator a, Iterator b) {
      assert(a.array_ == b.array_ && a.step_ == b.step_);
      return (a.index_ - b.index_) / a.step_;
    }
    friend bool operator==(Iterator a, Iterator b) {
      return a.array_ == b.array_ && a.index_ == b.index_ && a.step_ == b.step_;
    }
    friend bool operator!=(Iterator a, Iterator b) { return !(a == b); }
    friend bool operator<(Iterator a, Iterator b) { return a - b < 0; }
    friend bool operator>(Iterator a, Iterator b) { return b < a; }
    friend bool operator<=(Iterator a, Iterator b) { return !(b < a); }
    friend bool operator>=(Iterator a, Iterator b) { return !(a < b); }
  };

  class ConstIterator {
    const Array* array_ = nullptr;
    int index_ = 0;
    int step_ = 1;
    ConstIterator(const Array* array, int index, int step)
        : array_(array), index_(index), step_(step) {}
    friend class Array;

   public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;
    ConstIterator() = default;
    reference get() const { return (*array_)[index_]; }
    reference operator*() const { return get(); }
    pointer operator->() const { return std::addressof(get()); }
    reference operator[](difference_type n) const { return *(*this + n); }
    void next() { index_ += step_; }
    bool hasNext() const {
      return step_ > 0 ? index_ < array_->size_ : index_ >= 0;
    }
    ConstIterator& operator++() {
      next();
      return *this;
    }
    ConstIterator operator++(int) {
      auto old = *this;
      next();
      return old;
    }
    ConstIterator& operator--() {
      index_ -= step_;
      return *this;
    }
    ConstIterator operator--(int) {
      auto old = *this;
      --*this;
      return old;
    }
    ConstIterator& operator+=(difference_type n) {
      index_ += static_cast<int>(n) * step_;
      return *this;
    }
    ConstIterator& operator-=(difference_type n) { return *this += -n; }
    friend ConstIterator operator+(ConstIterator it, difference_type n) {
      return it += n;
    }
    friend ConstIterator operator+(difference_type n, ConstIterator it) {
      return it += n;
    }
    friend ConstIterator operator-(ConstIterator it, difference_type n) {
      return it -= n;
    }
    friend difference_type operator-(ConstIterator a, ConstIterator b) {
      assert(a.array_ == b.array_ && a.step_ == b.step_);
      return (a.index_ - b.index_) / a.step_;
    }
    friend bool operator==(ConstIterator a, ConstIterator b) {
      return a.array_ == b.array_ && a.index_ == b.index_ && a.step_ == b.step_;
    }
    friend bool operator!=(ConstIterator a, ConstIterator b) {
      return !(a == b);
    }
    friend bool operator<(ConstIterator a, ConstIterator b) {
      return a - b < 0;
    }
    friend bool operator>(ConstIterator a, ConstIterator b) { return b < a; }
    friend bool operator<=(ConstIterator a, ConstIterator b) {
      return !(b < a);
    }
    friend bool operator>=(ConstIterator a, ConstIterator b) {
      return !(a < b);
    }
  };

  Array() : Array(DEFAULT_CAPACITY) {}
  explicit Array(int capacity) {
    assert(capacity > 0);
    capacity_ = capacity;
    data_ = allocate(capacity_);
  }

  ~Array() { destroy(data_, size_); }

  Array(const Array& other)
      : Array(other.capacity_ > 0 ? other.capacity_ : DEFAULT_CAPACITY) {
    for (int i = 0; i < other.size_; ++i) {
      new (data_ + i) T(other.data_[i]);
      ++size_;
    }
  }

  Array(Array&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Array& operator=(const Array& other) {
    if (this != &other) {
      Array copy(other);
      swap(copy);
    }
    return *this;
  }

  Array& operator=(Array&& other) noexcept {
    if (this != &other) {
      destroy(data_, size_);
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void swap(Array& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
  int insert(const T& value) { return insert(size_, value); }
  int insert(int index, const T& value) {
    assert(index >= 0 && index <= size_);
    T saved(value);
    if (size_ == capacity_) {
      reallocate(nextCapacity());
    }
    if (index == size_) {
      new (data_ + size_) T(std::move(saved));
    } else {
      new (data_ + size_) T(std::move_if_noexcept(data_[size_ - 1]));
      for (int i = size_ - 1; i > index; --i) {
        data_[i] = std::move_if_noexcept(data_[i - 1]);
      }
      data_[index] = std::move(saved);
    }
    ++size_;
    return index;
  }
  void remove(int index) {
    checkIndex(index);
    for (int i = index; i + 1 < size_; ++i) {
      data_[i] = std::move_if_noexcept(data_[i + 1]);
    }
    data_[size_ - 1].~T();
    --size_;
  }
  const T& operator[](int index) const {
    checkIndex(index);
    return data_[index];
  }
  T& operator[](int index) {
    checkIndex(index);
    return data_[index];
  }
  int size() const { return size_; }
  Iterator iterator() { return Iterator(this, 0, 1); }
  ConstIterator iterator() const { return ConstIterator(this, 0, 1); }
  Iterator reverseIterator() { return Iterator(this, size_ - 1, -1); }
  ConstIterator reverseIterator() const {
    return ConstIterator(this, size_ - 1, -1);
  }
  Iterator begin() { return iterator(); }
  ConstIterator begin() const { return iterator(); }
  ConstIterator cbegin() const { return iterator(); }
  Iterator end() { return Iterator(this, size_, 1); }
  ConstIterator end() const { return ConstIterator(this, size_, 1); }
  ConstIterator cend() const { return ConstIterator(this, size_, 1); }
};
#endif  
