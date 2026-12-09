#include "ATM.hpp"

#include "Errors.hpp"
#include "Money.hpp"
#include "Storage.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace {
void requireNoExtra(std::istringstream& input) {
  std::string extra;
  if (input >> extra) throw BankError("Слишком много аргументов");
}

std::string readOptionalFilename(std::istringstream& input) {
  std::string filename;
  if (input >> filename) {
    requireNoExtra(input);
    return filename;
  }
  input.clear();
  return "bank_data.txt";
}
}

void ATM::printHelp() const {
  std::cout
      << "\nКоманды:\n"
      << "  client_add <id> <name> — создать клиента\n"
      << "  account_add <checking|savings> <account_id> <client_id> — открыть счёт\n"
      << "  deposit <account_id> <amount> — пополнить счёт\n"
      << "  withdraw <account_id> <amount> — снять деньги\n"
      << "  transfer <from_id> <to_id> <amount> — перевести деньги\n"
      << "  balance <account_id> — посмотреть баланс\n"
      << "  clients — список клиентов\n"
      << "  accounts — список счетов\n"
      << "  history [account_id] — история операций\n"
      << "  interest — начислить проценты\n"
      << "  stats — общая статистика\n"
      << "  save [filename] — сохранить данные\n"
      << "  load [filename] — загрузить данные\n"
      << "  help — показать справку\n"
      << "  quit — выйти из программы\n\n"
      << "Суммы вводятся в рублях. Например: 1250.50\n\n";
}

void ATM::printHistory(const std::string& accountId) const {
  std::vector<Transaction> selected;

  std::copy_if(
      bank_.transactions().begin(), bank_.transactions().end(),
      std::back_inserter(selected),
      [&accountId](const Transaction& transaction) {
        return accountId.empty() ||
               transaction.fromAccount() == accountId ||
               transaction.toAccount() == accountId;
      });

  if (selected.empty()) {
    std::cout << "(История пуста)\n";
    return;
  }

  std::for_each(
      selected.begin(), selected.end(),
      [](const Transaction& transaction) {
        std::string from = transaction.fromAccount().empty()
                               ? "-"
                               : transaction.fromAccount();
        std::string to = transaction.toAccount().empty()
                             ? "-"
                             : transaction.toAccount();

        std::cout << transaction.id() << " | "
                  << transactionTypeDisplayName(transaction.type()) << " | "
                  << formatMoney(transaction.amountKopecks()) << " руб. | "
                  << from << " -> " << to << '\n';
      });
}

void ATM::printStatistics() const {
  BankStatistics stats = bank_.statistics();

  std::cout << "Клиентов: " << stats.customerCount << '\n'
            << "Всего счетов: " << stats.accountCount << '\n'
            << "  Текущих счетов: " << stats.checkingCount << '\n'
            << "  Накопительных счетов: " << stats.savingsCount << '\n'
            << "Всего операций: " << stats.transactionCount << '\n'
            << "Пополнения: " << formatMoney(stats.depositsKopecks) << " руб.\n"
            << "Снятия: " << formatMoney(stats.withdrawalsKopecks) << " руб.\n"
            << "Переводы: " << formatMoney(stats.transfersKopecks) << " руб.\n"
            << "Начисленные проценты: " << formatMoney(stats.interestKopecks) << " руб.\n";
}

bool ATM::processCommand(const std::string& line) {
  std::istringstream input(line);
  std::string command;

  if (!(input >> command)) return true;

  if (command == "help") {
    requireNoExtra(input);
    printHelp();
  } else if (command == "quit") {
    requireNoExtra(input);
    return false;
  } else if (command == "client_add") {
    std::string id;
    std::string name;
    if (!(input >> id >> std::quoted(name))) {
      throw BankError("Использование: client_add <id> <name>");
    }
    requireNoExtra(input);

    bank_.createCustomer(id, name);
    std::cout << "Клиент успешно создан\n";
  } else if (command == "account_add") {
    std::string type;
    std::string id;
    std::string ownerId;
    if (!(input >> type >> id >> ownerId)) {
      throw BankError("Использование: account_add <checking|savings> <account_id> <client_id>");
    }
    requireNoExtra(input);

    if (type == "checking") {
      bank_.openCheckingAccount(id, ownerId);
    } else if (type == "savings") {
      bank_.openSavingsAccount(id, ownerId);
    } else {
      throw BankError("Неизвестный тип счёта");
    }
    std::cout << "Счёт успешно открыт\n";
  } else if (command == "deposit" || command == "withdraw") {
    std::string accountId;
    std::string amountText;
    if (!(input >> accountId >> amountText)) {
      throw BankError("Использование: deposit/withdraw <account_id> <amount>");
    }
    requireNoExtra(input);

    long long amount = parseMoney(amountText);
    if (command == "deposit") {
      bank_.deposit(accountId, amount);
      std::cout << "Счёт успешно пополнен\n";
    } else {
      bank_.withdraw(accountId, amount);
      std::cout << "Деньги успешно сняты\n";
    }
  } else if (command == "transfer") {
    std::string fromId;
    std::string toId;
    std::string amountText;
    if (!(input >> fromId >> toId >> amountText)) {
      throw BankError("Использование: transfer <from_id> <to_id> <amount>");
    }
    requireNoExtra(input);

    bank_.transfer(fromId, toId, parseMoney(amountText));
    std::cout << "Перевод успешно выполнен\n";
  } else if (command == "balance") {
    std::string accountId;
    if (!(input >> accountId)) throw BankError("Использование: balance <account_id>");
    requireNoExtra(input);

    Account* account = bank_.findAccount(accountId);
    if (account == nullptr) throw BankError("Счёт не найден");

    std::cout << "Счёт: " << account->id() << " | "
              << accountTypeDisplayName(account->type()) << " | владелец: "
              << account->ownerId() << " | баланс: "
              << formatMoney(account->balanceKopecks()) << " руб. | лимит снятия: "
              << formatMoney(account->withdrawalLimitKopecks()) << " руб.\n";
  } else if (command == "clients") {
    requireNoExtra(input);
    if (bank_.customers().empty()) {
      std::cout << "(Список клиентов пуст)\n";
    } else {
      for (const auto& customer : bank_.customers()) {
        std::cout << customer->id() << " | " << customer->name() << '\n';
      }
    }
  } else if (command == "accounts") {
    requireNoExtra(input);
    if (bank_.accounts().empty()) {
      std::cout << "(Список счетов пуст)\n";
    } else {
      for (const auto& account : bank_.accounts()) {
        std::cout << account->id() << " | "
                  << accountTypeDisplayName(account->type()) << " | владелец: "
                  << account->ownerId() << " | "
                  << formatMoney(account->balanceKopecks()) << " руб.\n";
      }
    }
  } else if (command == "history") {
    std::string accountId;
    if (!(input >> accountId)) input.clear();
    requireNoExtra(input);
    printHistory(accountId);
  } else if (command == "interest") {
    requireNoExtra(input);
    std::size_t count = bank_.applyMonthlyInterest();
    std::cout << "Проценты начислены для счетов: " << count << '\n';
  } else if (command == "stats") {
    requireNoExtra(input);
    printStatistics();
  } else if (command == "save") {
    std::string filename = readOptionalFilename(input);
    Storage::save(bank_, filename);
    std::cout << "Данные сохранены в файл: " << filename << '\n';
  } else if (command == "load") {
    std::string filename = readOptionalFilename(input);
    Storage::load(bank_, filename);
    std::cout << "Данные загружены из файла: " << filename << '\n';
  } else {
    throw BankError("Неизвестная команда");
  }

  return true;
}

void ATM::run() {
  std::cout << "===== БАНКОМАТ =====\n";
  printHelp();

  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      if (!processCommand(line)) break;
    } catch (const std::exception& error) {
      std::cout << "Ошибка: " << error.what() << '\n';
    }
  }
}
