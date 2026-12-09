#pragma once

#include "Bank.hpp"

#include <string>

class ATM final {
private:
  Bank bank_;

  bool processCommand(const std::string& line);
  void printHelp() const;
  void printHistory(const std::string& accountId) const;
  void printStatistics() const;

public:
  void run();
};
