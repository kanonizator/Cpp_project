#pragma once
#include <string>
#include <utility>

enum class TransactionType { Deposit, Withdrawal, Transfer, Interest };

std::string transactionTypeName(TransactionType type);
std::string transactionTypeDisplayName(TransactionType type);
TransactionType transactionTypeFromName(const std::string& name);

class Transaction final {
private:
  long long id_;
  TransactionType type_;
  long long amountKopecks_;
  std::string fromAccount_;
  std::string toAccount_;

public:
  Transaction(long long id, TransactionType type, long long amountKopecks,
              std::string fromAccount, std::string toAccount)
      : id_(id), type_(type), amountKopecks_(amountKopecks),
        fromAccount_(std::move(fromAccount)),
        toAccount_(std::move(toAccount)) {}

  Transaction(const Transaction&) = default;
  Transaction& operator=(const Transaction&) = default;
  Transaction(Transaction&&) noexcept = default;
  Transaction& operator=(Transaction&&) noexcept = default;

  long long id() const { return id_; }
  TransactionType type() const { return type_; }
  long long amountKopecks() const { return amountKopecks_; }
  const std::string& fromAccount() const { return fromAccount_; }
  const std::string& toAccount() const { return toAccount_; }
};
