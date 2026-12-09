#pragma once
#include "Registry.hpp"
#include <algorithm>
#include <cstddef>

template <typename T, typename Predicate>
T* findObject(Registry<T>& registry, Predicate predicate) {
  auto& items = registry.items();
  auto it = std::find_if(items.begin(), items.end(),
      [&predicate](const std::unique_ptr<T>& item) {
        return predicate(*item);
      });
  return it == items.end() ? nullptr : it->get();
}

template <typename T, typename Predicate>
std::size_t countObjects(const Registry<T>& registry, Predicate predicate) {
  const auto& items = registry.items();
  return static_cast<std::size_t>(
      std::count_if(items.begin(), items.end(),
          [&predicate](const std::unique_ptr<T>& item) {
            return predicate(*item);
          }));
}
