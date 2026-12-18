#ifndef BANK_SYSTEM_H
#define BANK_SYSTEM_H

#include "BankAccount.h"
#include <memory>
#include <string>
#include <vector>

// Контейнер для управления коллекцией банковских счетов
class BankSystem {
private:
    std::vector<std::unique_ptr<BankAccount>> accounts;

    void ensureNotEmpty(const std::string& operation) const;
    bool hasAccountNumber(const std::string& number) const;

public:
    void addAccount(std::unique_ptr<BankAccount> acc);
    void removeByIndex(int index);
    void removeByNumber(const std::string& number);

    void showAll() const;
    void showStats() const;

    void depositToAccount(const std::string& number, double amount);
    void withdrawFromAccount(const std::string& number, double amount);

    void sortByBalance();
    void sortByInterestRate();
    void sortByNumber();

    void findByNumber(const std::string& query) const;
    void findByOwner(const std::string& ownerQuery) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    int getSize() const;
    bool isEmpty() const;
    void clear();
};

#endif
