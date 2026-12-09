#include "Storage.hpp"

#include "Errors.hpp"

#include <fstream>
#include <iomanip>
#include <string>
#include <utility>

namespace {
const std::size_t MAX_SAVED_ITEMS = 100000;

std::size_t readSectionSize(std::ifstream& input, const std::string& expected) {
  std::string section;
  std::size_t count = 0;

  if (!(input >> section >> count) ||
      section != expected || count > MAX_SAVED_ITEMS) {
    throw BankError("Некорректный файл данных");
  }

  return count;
}
}

void Storage::save(const Bank& bank, const std::string& filename) {
  std::ofstream output(filename);
  if (!output) throw BankError("Не удалось открыть файл для сохранения");

  output << "ATM_DATA 1\n";

  output << "CUSTOMERS " << bank.customers().size() << '\n';
  for (const auto& customer : bank.customers()) {
    output << std::quoted(customer->id()) << ' '
           << std::quoted(customer->name()) << '\n';
  }

  output << "ACCOUNTS " << bank.accounts().size() << '\n';
  for (const auto& account : bank.accounts()) {
    output << accountTypeName(account->type()) << ' '
           << std::quoted(account->id()) << ' '
           << std::quoted(account->ownerId()) << ' '
           << account->balanceKopecks() << '\n';
  }

  output << "TRANSACTIONS " << bank.transactions().size() << '\n';
  for (const Transaction& transaction : bank.transactions()) {
    output << transaction.id() << ' '
           << transactionTypeName(transaction.type()) << ' '
           << transaction.amountKopecks() << ' '
           << std::quoted(transaction.fromAccount()) << ' '
           << std::quoted(transaction.toAccount()) << '\n';
  }

  if (!output) throw BankError("Ошибка при записи данных в файл");
}

void Storage::load(Bank& bank, const std::string& filename) {
  std::ifstream input(filename);
  if (!input) throw BankError("Не удалось открыть файл для загрузки");

  std::string header;
  int version = 0;
  if (!(input >> header >> version) || header != "ATM_DATA" || version != 1) {
    throw BankError("Неподдерживаемый формат или повреждённый файл");
  }

  Bank loaded;

  std::size_t customerCount = readSectionSize(input, "CUSTOMERS");
  for (std::size_t i = 0; i < customerCount; ++i) {
    std::string id;
    std::string name;
    if (!(input >> std::quoted(id) >> std::quoted(name))) {
      throw BankError("Некорректные данные клиента");
    }
    loaded.createCustomer(id, name);
  }

  std::size_t accountCount = readSectionSize(input, "ACCOUNTS");
  for (std::size_t i = 0; i < accountCount; ++i) {
    std::string type;
    std::string id;
    std::string ownerId;
    long long balance = 0;

    if (!(input >> type >> std::quoted(id) >> std::quoted(ownerId) >> balance)) {
      throw BankError("Некорректные данные счёта");
    }

    if (type == "checking") {
      loaded.openCheckingAccount(id, ownerId, balance);
    } else if (type == "savings") {
      loaded.openSavingsAccount(id, ownerId, balance);
    } else {
      throw BankError("Неизвестный тип счёта в файле данных");
    }
  }

  std::size_t transactionCount = readSectionSize(input, "TRANSACTIONS");
  for (std::size_t i = 0; i < transactionCount; ++i) {
    long long id = 0;
    std::string type;
    long long amount = 0;
    std::string from;
    std::string to;

    if (!(input >> id >> type >> amount
                >> std::quoted(from) >> std::quoted(to))) {
      throw BankError("Некорректные данные операции");
    }

    loaded.restoreTransaction(
        Transaction(id, transactionTypeFromName(type), amount, from, to));
  }

  std::string extra;
  if (input >> extra) throw BankError("Лишние данные в конце файла");

  bank = std::move(loaded);
}
