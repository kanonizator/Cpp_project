#include "Bank.hpp"

#include "Algorithms.hpp"
#include "Errors.hpp"

#include <utility>

void Bank::record(Transaction&& transaction) {
  transactions_.push_back(std::move(transaction));
  ++nextTransactionId_;
}

void Bank::createCustomer(const std::string& id, const std::string& name) {
  if (id.empty() || name.empty()) {
    throw BankError("Идентификатор и имя клиента не могут быть пустыми");
  }
  if (findCustomer(id) != nullptr) {
    throw BankError("Клиент с таким идентификатором уже существует");
  }

  customers_.add(std::make_unique<Customer>(id, name));
}

void Bank::openCheckingAccount(const std::string& id,
                               const std::string& ownerId,
                               long long initialBalance) {
  if (id.empty()) throw BankError("Идентификатор счёта не может быть пустым");
  if (findAccount(id) != nullptr) throw BankError("Счёт с таким идентификатором уже существует");
  if (findCustomer(ownerId) == nullptr) throw BankError("Клиент не найден");

  accounts_.add(
      std::make_unique<CheckingAccount>(id, ownerId, initialBalance));
}

void Bank::openSavingsAccount(const std::string& id,
                              const std::string& ownerId,
                              long long initialBalance) {
  if (id.empty()) throw BankError("Идентификатор счёта не может быть пустым");
  if (findAccount(id) != nullptr) throw BankError("Счёт с таким идентификатором уже существует");
  if (findCustomer(ownerId) == nullptr) throw BankError("Клиент не найден");

  accounts_.add(
      std::make_unique<SavingsAccount>(id, ownerId, initialBalance));
}

Customer* Bank::findCustomer(const std::string& id) {
  return findObject(customers_, [&id](const Customer& customer) {
    return customer.id() == id;
  });
}

Account* Bank::findAccount(const std::string& id) {
  return findObject(accounts_, [&id](const Account& account) {
    return account.id() == id;
  });
}

void Bank::deposit(const std::string& accountId, long long amountKopecks) {
  Account* account = findAccount(accountId);
  if (account == nullptr) throw BankError("Счёт не найден");
  if (amountKopecks <= 0) {
    throw BankError("Сумма должна быть положительной");
  }
  if (!account->canDeposit(amountKopecks)) {
    throw BankError("Превышен допустимый размер баланса");
  }

  record(Transaction(nextTransactionId_, TransactionType::Deposit,
                     amountKopecks, "", accountId));
  account->deposit(amountKopecks);
}

void Bank::withdraw(const std::string& accountId, long long amountKopecks) {
  Account* account = findAccount(accountId);
  if (account == nullptr) throw BankError("Счёт не найден");

  if (!account->canWithdraw(amountKopecks)) {
    if (amountKopecks > account->withdrawalLimitKopecks())
      throw BankError("Превышен лимит снятия");
    if (amountKopecks > account->balanceKopecks())
      throw BankError("Недостаточно средств");
    throw BankError("Сумма должна быть положительной");
  }

  record(Transaction(nextTransactionId_, TransactionType::Withdrawal,
                     amountKopecks, accountId, ""));
  account->withdraw(amountKopecks);
}

void Bank::transfer(const std::string& fromId, const std::string& toId,
                    long long amountKopecks) {
  if (fromId == toId) {
    throw BankError("Счета отправителя и получателя должны различаться");
  }

  Account* from = findAccount(fromId);
  Account* to = findAccount(toId);
  if (from == nullptr || to == nullptr) throw BankError("Счёт не найден");

  if (!from->canWithdraw(amountKopecks)) {
    if (amountKopecks > from->withdrawalLimitKopecks())
      throw BankError("Превышен лимит снятия");
    if (amountKopecks > from->balanceKopecks())
      throw BankError("Недостаточно средств");
    throw BankError("Сумма должна быть положительной");
  }
  if (!to->canDeposit(amountKopecks)) {
    throw BankError("Некорректная сумма перевода или превышен допустимый размер баланса счёта-получателя");
  }

  record(Transaction(nextTransactionId_, TransactionType::Transfer,
                     amountKopecks, fromId, toId));

  from->withdraw(amountKopecks);
  to->deposit(amountKopecks);
}

std::size_t Bank::applyMonthlyInterest() {
  std::size_t updatedAccounts = 0;

  for (const auto& account : accounts_.items()) {
    long long interest = account->monthlyInterestKopecks();
    if (interest == 0) continue;

    if (!account->canDeposit(interest)) {
      throw BankError("Невозможно начислить проценты: превышен допустимый размер баланса");
    }

    record(Transaction(nextTransactionId_, TransactionType::Interest,
                       interest, "", account->id()));
    account->deposit(interest);
    ++updatedAccounts;
  }

  return updatedAccounts;
}

BankStatistics Bank::statistics() const {
  BankStatistics result;

  result.customerCount = customers_.size();
  result.accountCount = accounts_.size();
  result.transactionCount = transactions_.size();

  result.checkingCount = countObjects(
      accounts_, [](const Account& account) {
        return account.type() == AccountType::Checking;
      });

  result.savingsCount = countObjects(
      accounts_, [](const Account& account) {
        return account.type() == AccountType::Savings;
      });

  for (const Transaction& transaction : transactions_) {
    switch (transaction.type()) {
      case TransactionType::Deposit:
        result.depositsKopecks += transaction.amountKopecks();
        break;
      case TransactionType::Withdrawal:
        result.withdrawalsKopecks += transaction.amountKopecks();
        break;
      case TransactionType::Transfer:
        result.transfersKopecks += transaction.amountKopecks();
        break;
      case TransactionType::Interest:
        result.interestKopecks += transaction.amountKopecks();
        break;
    }
  }

  return result;
}

void Bank::restoreTransaction(Transaction transaction) {
  if (transaction.id() <= 0 || transaction.amountKopecks() <= 0) {
    throw BankError("Некорректная операция в файле данных");
  }

  long long restoredId = transaction.id();
  transactions_.push_back(std::move(transaction));
  if (restoredId >= nextTransactionId_) nextTransactionId_ = restoredId + 1;
}

void Bank::clear() {
  customers_.clear();
  accounts_.clear();
  transactions_.clear();
  nextTransactionId_ = 1;
}

const std::vector<std::unique_ptr<Customer>>& Bank::customers() const {
  return customers_.items();
}

const std::vector<std::unique_ptr<Account>>& Bank::accounts() const {
  return accounts_.items();
}

const std::vector<Transaction>& Bank::transactions() const {
  return transactions_;
}
