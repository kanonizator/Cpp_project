#include "Transaction.hpp"
#include "Errors.hpp"

std::string transactionTypeName(TransactionType type) {
  switch (type) {
    case TransactionType::Deposit: return "deposit";
    case TransactionType::Withdrawal: return "withdrawal";
    case TransactionType::Transfer: return "transfer";
    case TransactionType::Interest: return "interest";
  }
  return "unknown";
}

std::string transactionTypeDisplayName(TransactionType type) {
  switch (type) {
    case TransactionType::Deposit: return "Пополнение";
    case TransactionType::Withdrawal: return "Снятие";
    case TransactionType::Transfer: return "Перевод";
    case TransactionType::Interest: return "Начисление процентов";
  }
  return "Неизвестная операция";
}

TransactionType transactionTypeFromName(const std::string& name) {
  if (name == "deposit") return TransactionType::Deposit;
  if (name == "withdrawal") return TransactionType::Withdrawal;
  if (name == "transfer") return TransactionType::Transfer;
  if (name == "interest") return TransactionType::Interest;
  throw BankError("Неизвестный тип операции в файле");
}
