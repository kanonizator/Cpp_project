#pragma once

#include "Bank.hpp"

#include <string>

class Storage final {
public:
  static void save(const Bank& bank, const std::string& filename);
  static void load(Bank& bank, const std::string& filename);
};
