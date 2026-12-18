#include "BankSystem.h"
#include "BankExceptions.h"
#include "CheckingAccount.h"
#include "CreditAccount.h"
#include "SavingsAccount.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>

void BankSystem::ensureNotEmpty(const std::string& operation) const {
    if (accounts.empty()) {
        throw std::logic_error("База счетов пуста - невозможно выполнить операцию (" + operation + ")");
    }
}

bool BankSystem::hasAccountNumber(const std::string& number) const {
    return std::any_of(accounts.begin(), accounts.end(),
        [&number](const std::unique_ptr<BankAccount>& acc) {
            return acc->getAccountNumber() == number;
        });
}

void BankSystem::addAccount(std::unique_ptr<BankAccount> acc) {
    if (!acc) {
        throw std::invalid_argument("Попытка добавить пустой счет");
    }
    if (hasAccountNumber(acc->getAccountNumber())) {
        throw std::invalid_argument("Счет с номером " + acc->getAccountNumber() + " уже существует");
    }
    accounts.push_back(std::move(acc));
}

void BankSystem::removeByIndex(int index) {
    ensureNotEmpty("удаление по индексу");
    if (index < 0 || index >= static_cast<int>(accounts.size())) {
        throw std::out_of_range("Индекс " + std::to_string(index) +
                                " вне диапазона (0-" + std::to_string(accounts.size() - 1) + ")");
    }
    std::string removedNum = accounts[index]->getAccountNumber();
    accounts.erase(accounts.begin() + index);
    std::cout << "Счет №" << removedNum << " удален." << std::endl;
}

void BankSystem::removeByNumber(const std::string& number) {
    ensureNotEmpty("удаление по номеру");
    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&number](const std::unique_ptr<BankAccount>& acc) {
            return acc->getAccountNumber() == number;
        });
    if (it == accounts.end()) {
        throw std::out_of_range("Счет с номером \"" + number + "\" не найден");
    }
    accounts.erase(it);
    std::cout << "Счет №" << number << " удален." << std::endl;
}

void BankSystem::showAll() const {
    ensureNotEmpty("просмотр списка счетов");
    std::cout << "\n=== Список банковских счетов (" << accounts.size() << ") ===" << std::endl;
    for (size_t i = 0; i < accounts.size(); ++i) {
        std::cout << i << ". ";
        accounts[i]->printInfo();
    }
}

void BankSystem::showStats() const {
    ensureNotEmpty("подсчет статистики");
    std::map<std::string, int> countByType;
    std::map<std::string, double> sumByType;
    double totalBalance = 0.0;
    int debtCount = 0;

    for (const auto& acc : accounts) {
        std::string type = acc->getType();
        countByType[type]++;
        sumByType[type] += acc->getBalance();
        totalBalance += acc->getBalance();
        if (acc->hasDebt()) {
            debtCount++;
        }
    }

    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n=== Статистика банковской системы ===" << std::endl;
    std::cout << "Всего счетов: " << accounts.size() << std::endl;
    std::cout << "Счетов с задолженностью: " << debtCount << std::endl;
    std::cout << "Суммарный баланс по всем счетам: " << totalBalance << " руб." << std::endl;
    std::cout << "По типам счетов:" << std::endl;
    for (const auto& [type, cnt] : countByType) {
        std::cout << "  " << type << ": " << cnt
                  << " шт., сумма: " << sumByType[type] << " руб." << std::endl;
    }

    std::cout.flags(flags);
    std::cout.precision(prec);
}

void BankSystem::depositToAccount(const std::string& number, double amount) {
    ensureNotEmpty("пополнение счета");
    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&number](const std::unique_ptr<BankAccount>& acc) {
            return acc->getAccountNumber() == number;
        });
    if (it == accounts.end()) {
        throw std::out_of_range("Счет с номером \"" + number + "\" не найден");
    }
    (*it)->deposit(amount);
    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "Счет №" << number << " пополнен. Новый баланс: "
              << (*it)->getBalance() << " руб." << std::endl;
    std::cout.flags(flags);
    std::cout.precision(prec);
}

void BankSystem::withdrawFromAccount(const std::string& number, double amount) {
    ensureNotEmpty("снятие со счета");
    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&number](const std::unique_ptr<BankAccount>& acc) {
            return acc->getAccountNumber() == number;
        });
    if (it == accounts.end()) {
        throw std::out_of_range("Счет с номером \"" + number + "\" не найден");
    }
    (*it)->withdraw(amount);
    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "Со счета №" << number << " сняты средства. Новый баланс: "
              << (*it)->getBalance() << " руб." << std::endl;
    std::cout.flags(flags);
    std::cout.precision(prec);
}

void BankSystem::sortByBalance() {
    ensureNotEmpty("сортировка по балансу");
    std::sort(accounts.begin(), accounts.end(),
        [](const std::unique_ptr<BankAccount>& a, const std::unique_ptr<BankAccount>& b) {
            if (a->getBalance() != b->getBalance()) {
                return a->getBalance() < b->getBalance();
            }
            return a->getAccountNumber() < b->getAccountNumber();
        });
    std::cout << "Счета отсортированы по балансу (по возрастанию)." << std::endl;
    showAll();
}

void BankSystem::sortByInterestRate() {
    ensureNotEmpty("сортировка по процентной ставке");
    std::sort(accounts.begin(), accounts.end(),
        [](const std::unique_ptr<BankAccount>& a, const std::unique_ptr<BankAccount>& b) {
            if (a->getInterestRate() != b->getInterestRate()) {
                return a->getInterestRate() < b->getInterestRate();
            }
            return a->getAccountNumber() < b->getAccountNumber();
        });
    std::cout << "Счета отсортированы по процентной ставке (по возрастанию)." << std::endl;
    showAll();
}

void BankSystem::sortByNumber() {
    ensureNotEmpty("сортировка по номеру счета");
    std::sort(accounts.begin(), accounts.end(),
        [](const std::unique_ptr<BankAccount>& a, const std::unique_ptr<BankAccount>& b) {
            return a->getAccountNumber() < b->getAccountNumber();
        });
    std::cout << "Счета отсортированы по номеру счета." << std::endl;
    showAll();
}

void BankSystem::findByNumber(const std::string& query) const {
    ensureNotEmpty("поиск по номеру");
    bool found = false;
    std::cout << "\nРезультаты поиска по номеру \"" << query << "\":" << std::endl;
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i]->getAccountNumber().find(query) != std::string::npos) {
            std::cout << i << ". ";
            accounts[i]->printInfo();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Счета с таким номером не найдены." << std::endl;
    }
}

void BankSystem::findByOwner(const std::string& ownerQuery) const {
    ensureNotEmpty("поиск по владельцу");
    bool found = false;
    std::cout << "\nРезультаты поиска по владельцу \"" << ownerQuery << "\":" << std::endl;
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i]->getOwner().find(ownerQuery) != std::string::npos) {
            std::cout << i << ". ";
            accounts[i]->printInfo();
            found = true;
        }
    }
    if (!found) {
        std::cout << "Счета указанного владельца не найдены." << std::endl;
    }
}

void BankSystem::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw FileIOException(filename, "открытия для записи");
    }

    out << accounts.size() << '\n';
    for (const auto& acc : accounts) {
        acc->saveToFile(out);
    }

    if (!out) {
        throw std::runtime_error("Ошибка записи данных в файл \"" + filename + "\"");
    }
    std::cout << "Сохранено счетов: " << accounts.size() << " -> " << filename << std::endl;
}

void BankSystem::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw FileIOException(filename, "открытия для чтения");
    }

    int count = 0;
    if (!(in >> count) || count < 0) {
        throw DataFormatException("некорректное количество счетов в заголовке файла");
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Чтение во временный вектор гарантирует сохранность текущих данных при ошибке разбора
    std::vector<std::unique_ptr<BankAccount>> loaded;
    loaded.reserve(static_cast<size_t>(count));
    std::set<std::string> seenNumbers;

    for (int i = 0; i < count; ++i) {
        std::string tag;
        if (!std::getline(in, tag)) {
            throw DataFormatException("неожиданный конец файла на записи #" + std::to_string(i));
        }
        tag = BankAccount::stripCR(tag);

        std::unique_ptr<BankAccount> acc;
        if (tag == "Savings") {
            acc = std::make_unique<SavingsAccount>();
        } else if (tag == "Checking") {
            acc = std::make_unique<CheckingAccount>();
        } else if (tag == "Credit") {
            acc = std::make_unique<CreditAccount>();
        } else {
            throw DataFormatException("неизвестный тип счета \"" + tag + "\"");
        }

        acc->loadFromFile(in);
        if (!seenNumbers.insert(acc->getAccountNumber()).second) {
            throw DataFormatException("дублирующийся номер счета \"" + acc->getAccountNumber() + "\"");
        }
        loaded.push_back(std::move(acc));
    }

    accounts = std::move(loaded);
    std::cout << "Загружено счетов: " << accounts.size() << " <- " << filename << std::endl;
}

int BankSystem::getSize() const { return static_cast<int>(accounts.size()); }
bool BankSystem::isEmpty() const { return accounts.empty(); }
void BankSystem::clear() { accounts.clear(); }
