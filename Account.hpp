#pragma once
#include <string>
#include <utility>

enum class AccountType { Checking, Savings };

std::string accountTypeName(AccountType type);
std::string accountTypeDisplayName(AccountType type);
AccountType accountTypeFromName(const std::string& name);

class Account {
private:
  std::string id_;
  std::string ownerId_;
  long long balanceKopecks_;
  long long withdrawalLimitKopecks_;

protected:
  Account(std::string id, std::string ownerId,
          long long balanceKopecks, long long withdrawalLimitKopecks);

public:
  virtual ~Account() = default;

  const std::string& id() const;
  const std::string& ownerId() const;
  long long balanceKopecks() const;
  long long withdrawalLimitKopecks() const;

  bool canDeposit(long long amount) const noexcept;
  bool canWithdraw(long long amount) const noexcept;
  void deposit(long long amount);
  void withdraw(long long amount);

  virtual AccountType type() const noexcept = 0;
  virtual long long monthlyInterestKopecks() const noexcept = 0;
};

class CheckingAccount final : public Account {
public:
  CheckingAccount(const std::string& id, const std::string& ownerId,
                  long long balanceKopecks = 0);
  AccountType type() const noexcept override;
  long long monthlyInterestKopecks() const noexcept override;
};

class SavingsAccount final : public Account {
public:
  SavingsAccount(const std::string& id, const std::string& ownerId,
                 long long balanceKopecks = 0);
  AccountType type() const noexcept override;
  long long monthlyInterestKopecks() const noexcept override;
};
