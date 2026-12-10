#pragma once
#include <stdexcept>
#include <string>

class BankError : public std::runtime_error {
public:
  explicit BankError(const std::string& message)
      : std::runtime_error(message) {}
};
