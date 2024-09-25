#pragma once

#include <cassert>
#include <cstddef>
#include <iostream>

template <class T>
class vector {
public:
  using value_type = T;

  using reference = T&;
  using const_reference = const T&;

  using pointer = T*;
  using const_pointer = const T*;

  using iterator = pointer;
  using const_iterator = const_pointer;

public:
  vector() noexcept
      : _data(nullptr)
      , _size(0)
      , _capacity(0) {}

  vector(const vector& other)
      : vector(other, other._size) {}

  vector(vector&& other) noexcept
      : vector() {
    swap(other);
  }

  vector& operator=(const vector& other) {
    if (this == &other) {
      return *this;
    }
    vector(other).swap(*this);
    return *this;
  }

  vector& operator=(vector&& other) noexcept {
    if (this == &other) {
      return *this;
    }
    vector temp;
    other.swap(temp);
    swap(temp);
    return *this;
  }

  vector(std::initializer_list<T> list)
      : vector() {
    reserve(list.size());
    for (const auto& elem : list) {
      push_back(std::move(elem));
    }
  }

  ~vector() noexcept {
    while (_size != 0) {
      pop_back();
    }
    operator delete(_data);
  }

private:
  vector(const vector& other, size_t capacity)
      : _data(capacity == 0 ? nullptr : static_cast<T*>(operator new(sizeof(T) * capacity)))
      , _size(other._size)
      , _capacity(capacity) {
    assert(capacity >= other._size);

    for (size_t i = 0; i < _size; ++i) {
      try {
        new (_data + i) T(other._data[i]);
      } catch (...) {
        for (size_t j = 0; j < i; ++j) {
          _data[j].~T();
        }
        operator delete(_data);
        throw;
      }
    }
  }

public:
  reference operator[](size_t index) {
    assert(index < _size);
    return _data[index];
  }

  const_reference operator[](size_t index) const {
    assert(index < _size);
    return _data[index];
  }

  pointer data() noexcept {
    return _data;
  }

  [[nodiscard]] const_pointer data() const noexcept {
    return _data;
  }

  [[nodiscard]] size_t size() const noexcept {
    return _size;
  }

  reference front() {
    return *_data;
  }

  [[nodiscard]] const_reference front() const {
    return *_data;
  }

  reference back() {
    return _data[_size - 1];
  }

  [[nodiscard]] const_reference back() const {
    return _data[_size - 1];
  }

  void push_back(const_reference value) {
    assert(_size <= _capacity);
    if (_size == _capacity) {
      vector tmp(*this, _capacity == 0 ? 1 : _capacity * 2);
      tmp.push_back(value);
      swap(tmp);
    } else {
      new (_data + _size) T(value);
      ++_size;
    }
  }

  void push_back(T&& value) {
    assert(_size <= _capacity);
    if (_size == _capacity) {
      vector tmp(*this, _capacity == 0 ? 1 : _capacity * 2);
      tmp.push_back(std::move(value));
      swap(tmp);
    } else {
      new (_data + _size) T(std::move(value));
      ++_size;
    }
  }

  void pop_back() noexcept {
    assert(_size != 0);
    --_size;
    _data[_size].~T();
  }

  [[nodiscard]] bool empty() const noexcept {
    return _size == 0;
  }

  [[nodiscard]] size_t capacity() const noexcept {
    return _capacity;
  }

  void reserve(size_t new_capacity) {
    if (new_capacity > _capacity) {
      vector new_vector(*this, new_capacity);
      swap(new_vector);
    }
  }

  void shrink_to_fit() {
    if (_capacity != _size) {
      vector new_vector(*this, _size);
      swap(new_vector);
    }
  }

  void clear() noexcept {
    while (!empty()) {
      pop_back();
    }
  }

  void swap(vector& other) noexcept {
    std::swap(_data, other._data);
    std::swap(_size, other._size);
    std::swap(_capacity, other._capacity);
  }

  iterator begin() noexcept {
    return _data;
  }

  iterator end() noexcept {
    return _data + _size;
  }

  [[nodiscard]] const_iterator begin() const noexcept {
    return _data;
  }

  [[nodiscard]] const_iterator end() const noexcept {
    return _data + _size;
  }

  iterator insert(const_iterator pos, const T& value) {
    size_t index = pos - begin();
    if (_capacity == _size) {
      vector(*this, _capacity == 0 ? 1 : _capacity * 2).swap(*this);
    }

    for (size_t i{_size}; i > index; --i) {
      new (_data + i) T(std::move(_data[i - 1]));
      _data[i - 1].~T();
    }

    new (_data + index) T(value);
    ++_size;

    return begin() + index;
  }

  iterator erase(const_iterator pos) {
    return erase(pos, pos + 1);
  }

  iterator erase(const_iterator first, const_iterator last) {
    size_t start = first - begin();
    size_t end = last - begin();
    size_t num_elements_to_remove = end - start;

    for (size_t i = start; i < end; ++i) {
      _data[i].~T();
    }

    for (size_t i = end; i < _size; ++i) {
      new (_data + i - num_elements_to_remove) T(std::move(_data[i]));
      _data[i].~T();
    }
    _size -= num_elements_to_remove;

    return begin() + start;
  }

  friend std::ostream& operator<<(std::ostream& os, const vector& vec) {
    for (const auto& elem : vec) {
      os << elem << ' ';
    }
    os << '\n';
    return os;
  }

private:
  T* _data;
  size_t _size;
  size_t _capacity;
};
