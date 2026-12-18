#include "BankAccount.h"
#include "BankExceptions.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>

BankAccount::BankAccount() : accountNumber(""), owner(""), balance(0.0) {}

BankAccount::BankAccount(const std::string& number, const std::string& ownerName, double initialBalance)
    : balance(initialBalance) {
    setAccountNumber(number);
    setOwner(ownerName);
}

std::string BankAccount::getAccountNumber() const { return accountNumber; }
std::string BankAccount::getOwner() const { return owner; }
double BankAccount::getBalance() const { return balance; }

void BankAccount::setAccountNumber(const std::string& number) {
    if (number.empty()) {
        throw std::invalid_argument("Номер счета не может быть пустым");
    }
    bool hasSpace = std::any_of(number.begin(), number.end(),
        [](unsigned char ch) { return std::isspace(ch) != 0; });
    if (hasSpace) {
        throw std::invalid_argument("Номер счета не должен содержать пробелы");
    }
    accountNumber = number;
}

void BankAccount::setOwner(const std::string& ownerName) {
    if (ownerName.empty()) {
        throw std::invalid_argument("ФИО владельца не может быть пустым");
    }
    owner = ownerName;
}

void BankAccount::setBalance(double newBalance) {
    if (newBalance < 0.0 || newBalance > 1e12) {
        throw std::out_of_range("Баланс должен быть в диапазоне от 0.00 до 1000000000000.00");
    }
    balance = newBalance;
}

void BankAccount::deposit(double amount) {
    if (amount <= 0.0 || amount > 1e12) {
        throw std::out_of_range("Сумма пополнения должна быть больше 0 и не превышать 1e12");
    }
    balance += amount;
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0.0 || amount > 1e12) {
        throw std::out_of_range("Сумма снятия должна быть больше 0 и не превышать 1e12");
    }
    if (amount > balance) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "на счете " << accountNumber << " доступно " << balance
            << " руб., запрошено " << amount << " руб.";
        throw InsufficientFundsException(oss.str());
    }
    balance -= amount;
}

bool BankAccount::hasDebt() const {
    return balance < 0.0;
}

std::string BankAccount::stripCR(std::string s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
    return s;
}
