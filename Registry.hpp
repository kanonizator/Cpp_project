#pragma once
#include "Errors.hpp"
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

template <typename T>
class Registry {
private:
  std::vector<std::unique_ptr<T>> items_;

public:
  void add(std::unique_ptr<T> item) {
    if (!item) throw BankError("Нельзя добавить пустой объект");
    items_.push_back(std::move(item));
  }

  std::size_t size() const { return items_.size(); }
  void clear() { items_.clear(); }

  std::vector<std::unique_ptr<T>>& items() { return items_; }
  const std::vector<std::unique_ptr<T>>& items() const { return items_; }
};
