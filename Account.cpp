#include "Account.hpp"
#include "Errors.hpp"
#include <limits>

Account::Account(std::string id, std::string ownerId,
                 long long balanceKopecks, long long withdrawalLimitKopecks)
    : id_(std::move(id)), ownerId_(std::move(ownerId)),
      balanceKopecks_(balanceKopecks),
      withdrawalLimitKopecks_(withdrawalLimitKopecks) {
  if (balanceKopecks_ < 0)
    throw BankError("Начальный баланс не может быть отрицательным");
}

const std::string& Account::id() const { return id_; }
const std::string& Account::ownerId() const { return ownerId_; }
long long Account::balanceKopecks() const { return balanceKopecks_; }
long long Account::withdrawalLimitKopecks() const {
  return withdrawalLimitKopecks_;
}

bool Account::canDeposit(long long amount) const noexcept {
  return amount > 0 &&
      amount <= std::numeric_limits<long long>::max() - balanceKopecks_;
}

bool Account::canWithdraw(long long amount) const noexcept {
  return amount > 0 && amount <= balanceKopecks_ &&
      amount <= withdrawalLimitKopecks_;
}

void Account::deposit(long long amount) {
  if (amount <= 0) throw BankError("Сумма должна быть положительной");
  if (!canDeposit(amount)) throw BankError("Превышен допустимый размер баланса");
  balanceKopecks_ += amount;
}

void Account::withdraw(long long amount) {
  if (amount <= 0) throw BankError("Сумма должна быть положительной");
  if (amount > withdrawalLimitKopecks_)
    throw BankError("Превышен лимит снятия");
  if (amount > balanceKopecks_) throw BankError("Недостаточно средств");
  balanceKopecks_ -= amount;
}

CheckingAccount::CheckingAccount(const std::string& id,
                                 const std::string& ownerId,
                                 long long balanceKopecks)
    : Account(id, ownerId, balanceKopecks, 50000) {}

AccountType CheckingAccount::type() const noexcept {
  return AccountType::Checking;
}

long long CheckingAccount::monthlyInterestKopecks() const noexcept {
  return 0;
}

SavingsAccount::SavingsAccount(const std::string& id,
                               const std::string& ownerId,
                               long long balanceKopecks)
    : Account(id, ownerId, balanceKopecks, 20000) {}

AccountType SavingsAccount::type() const noexcept {
  return AccountType::Savings;
}

long long SavingsAccount::monthlyInterestKopecks() const noexcept {
  return balanceKopecks() / 100;
}

std::string accountTypeName(AccountType type) {
  return type == AccountType::Checking ? "checking" : "savings";
}

std::string accountTypeDisplayName(AccountType type) {
  if (type == AccountType::Checking) return "Текущий счёт";
  return "Накопительный счёт";
}

AccountType accountTypeFromName(const std::string& name) {
  if (name == "checking") return AccountType::Checking;
  if (name == "savings") return AccountType::Savings;
  throw BankError("Неизвестный тип счёта");
}
