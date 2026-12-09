#pragma once

#include "Account.hpp"
#include "Customer.hpp"
#include "Registry.hpp"
#include "Transaction.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct BankStatistics {
  std::size_t customerCount = 0;
  std::size_t accountCount = 0;
  std::size_t checkingCount = 0;
  std::size_t savingsCount = 0;
  std::size_t transactionCount = 0;

  long long depositsKopecks = 0;
  long long withdrawalsKopecks = 0;
  long long transfersKopecks = 0;
  long long interestKopecks = 0;
};

class Bank final {
private:
  Registry<Customer> customers_;
  Registry<Account> accounts_;
  std::vector<Transaction> transactions_;
  long long nextTransactionId_ = 1;

  void record(Transaction&& transaction);

public:
  Bank() = default;

  Bank(const Bank&) = delete;
  Bank& operator=(const Bank&) = delete;
  Bank(Bank&&) noexcept = default;
  Bank& operator=(Bank&&) noexcept = default;

  void createCustomer(const std::string& id, const std::string& name);

  void openCheckingAccount(const std::string& id,
                           const std::string& ownerId,
                           long long initialBalance = 0);

  void openSavingsAccount(const std::string& id,
                          const std::string& ownerId,
                          long long initialBalance = 0);

  Customer* findCustomer(const std::string& id);
  Account* findAccount(const std::string& id);

  void deposit(const std::string& accountId, long long amountKopecks);
  void withdraw(const std::string& accountId, long long amountKopecks);
  void transfer(const std::string& fromId, const std::string& toId,
                long long amountKopecks);

  std::size_t applyMonthlyInterest();
  BankStatistics statistics() const;

  void restoreTransaction(Transaction transaction);
  void clear();

  const std::vector<std::unique_ptr<Customer>>& customers() const;
  const std::vector<std::unique_ptr<Account>>& accounts() const;
  const std::vector<Transaction>& transactions() const;
};
