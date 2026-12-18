#include "SavingsAccount.h"
#include "BankExceptions.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

SavingsAccount::SavingsAccount()
    : BankAccount(), interestRate(5.0), minBalance(0.0) {}

SavingsAccount::SavingsAccount(const std::string& number, const std::string& owner,
                               double balance, double rate, double minBal)
    : BankAccount(number, owner, balance) {
    setInterestRate(rate);
    setMinBalance(minBal);
    setBalance(balance);
    if (this->balance < minBalance) {
        throw std::out_of_range("Начальный баланс не может быть ниже неснижаемого остатка");
    }
}

double SavingsAccount::getMinBalance() const { return minBalance; }

void SavingsAccount::setInterestRate(double rate) {
    if (rate < 0.1 || rate > 50.0) {
        throw std::out_of_range("Процентная ставка сберегательного счета должна быть от 0.1 до 50.0%");
    }
    interestRate = rate;
}

void SavingsAccount::setMinBalance(double minBal) {
    if (minBal < 0.0 || minBal > 1e12) {
        throw std::out_of_range("Неснижаемый остаток должен быть от 0.00 до 1e12");
    }
    minBalance = minBal;
}

double SavingsAccount::getInterestRate() const { return interestRate; }
std::string SavingsAccount::getType() const { return "Сберегательный"; }
std::string SavingsAccount::getTypeTag() const { return "Savings"; }

double SavingsAccount::calculateAnnualProjection() const {
    return balance * (interestRate / 100.0);
}

void SavingsAccount::withdraw(double amount) {
    if (amount <= 0.0 || amount > 1e12) {
        throw std::out_of_range("Сумма снятия должна быть больше 0 и не превышать 1e12");
    }
    if (balance - amount < minBalance) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "на счете " << accountNumber << " нельзя опуститься ниже неснижаемого остатка "
            << minBalance << " руб. (доступно к снятию " << (balance - minBalance) << " руб.)";
        throw InsufficientFundsException(oss.str());
    }
    balance -= amount;
}

void SavingsAccount::printInfo() const {
    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "[Сберегательный] №" << accountNumber
              << " | Владелец: " << owner
              << " | Баланс: " << balance << " руб."
              << " | Ставка: " << interestRate << "%"
              << " | Несниж. остаток: " << minBalance << " руб."
              << " | Доход/год: +" << calculateAnnualProjection() << " руб." << std::endl;
    std::cout.flags(flags);
    std::cout.precision(prec);
}

void SavingsAccount::saveToFile(std::ofstream& out) const {
    std::ios::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();
    out << std::fixed << std::setprecision(2)
        << getTypeTag() << '\n'
        << accountNumber << '\n'
        << owner << '\n'
        << balance << '\n'
        << interestRate << '\n'
        << minBalance << '\n';
    out.flags(flags);
    out.precision(prec);
}

void SavingsAccount::loadFromFile(std::ifstream& in) {
    std::string num, own;
    double bal = 0.0, rate = 0.0, minBal = 0.0;

    if (!std::getline(in, num)) throw DataFormatException("ожидался номер сберегательного счета");
    if (!std::getline(in, own)) throw DataFormatException("ожидался владелец сберегательного счета");
    if (!(in >> bal)) throw DataFormatException("ожидался баланс сберегательного счета");
    if (!(in >> rate)) throw DataFormatException("ожидалась ставка сберегательного счета");
    if (!(in >> minBal)) throw DataFormatException("ожидался неснижаемый остаток");
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try {
        setAccountNumber(stripCR(num));
        setOwner(stripCR(own));
        setInterestRate(rate);
        setMinBalance(minBal);
        setBalance(bal);
        if (balance < minBalance) {
            throw std::out_of_range("баланс в файле ниже неснижаемого остатка");
        }
    } catch (const std::exception& e) {
        throw DataFormatException(e.what());
    }
}

double SavingsAccount::applyInterest() {
    double added = calculateAnnualProjection();
    balance += added;
    return added;
}
