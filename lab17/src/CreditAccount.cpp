#include "CreditAccount.h"
#include "BankExceptions.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

CreditAccount::CreditAccount()
    : BankAccount(), interestRate(19.9), creditLimit(100000.0) {}

CreditAccount::CreditAccount(const std::string& number, const std::string& owner,
                             double balance, double rate, double limit)
    : BankAccount(number, owner, balance) {
    setInterestRate(rate);
    setCreditLimit(limit);
    setBalance(balance);
}

double CreditAccount::getCreditLimit() const { return creditLimit; }

void CreditAccount::setBalance(double newBalance) {
    if (newBalance < -creditLimit || newBalance > 1e12) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "Баланс кредитного счета должен быть в диапазоне от -" << creditLimit
            << " до 1000000000000.00";
        throw std::out_of_range(oss.str());
    }
    balance = newBalance;
}

void CreditAccount::setInterestRate(double rate) {
    if (rate < 1.0 || rate > 60.0) {
        throw std::out_of_range("Процентная ставка кредитного счета должна быть от 1.0 до 60.0%");
    }
    interestRate = rate;
}

void CreditAccount::setCreditLimit(double limit) {
    if (limit < 1000.0 || limit > 1e8) {
        throw std::out_of_range("Кредитный лимит должен быть от 1000.00 до 100000000.00 руб.");
    }
    creditLimit = limit;
}

double CreditAccount::getInterestRate() const { return interestRate; }
std::string CreditAccount::getType() const { return "Кредитный"; }
std::string CreditAccount::getTypeTag() const { return "Credit"; }

double CreditAccount::calculateAnnualProjection() const {
    if (balance < 0.0) {
        return balance * (interestRate / 100.0);
    }
    return 0.0;
}

void CreditAccount::withdraw(double amount) {
    if (amount <= 0.0 || amount > 1e12) {
        throw std::out_of_range("Сумма снятия должна быть больше 0 и не превышать 1e12");
    }
    if (balance - amount < -creditLimit) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "на кредитном счете " << accountNumber << " превышен лимит "
            << creditLimit << " руб. (доступно с учетом овердрафта " << getAvailableCredit() << " руб.)";
        throw InsufficientFundsException(oss.str());
    }
    balance -= amount;
}

void CreditAccount::printInfo() const {
    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "[Кредитный]      №" << accountNumber
              << " | Владелец: " << owner
              << " | Баланс: " << balance << " руб."
              << " | Ставка: " << interestRate << "%"
              << " | Лимит: " << creditLimit << " руб."
              << " | Доступно: " << getAvailableCredit() << " руб." << std::endl;
    std::cout.flags(flags);
    std::cout.precision(prec);
}

void CreditAccount::saveToFile(std::ofstream& out) const {
    std::ios::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();
    out << std::fixed << std::setprecision(2)
        << getTypeTag() << '\n'
        << accountNumber << '\n'
        << owner << '\n'
        << balance << '\n'
        << interestRate << '\n'
        << creditLimit << '\n';
    out.flags(flags);
    out.precision(prec);
}

void CreditAccount::loadFromFile(std::ifstream& in) {
    std::string num, own;
    double bal = 0.0, rate = 0.0, limit = 0.0;

    if (!std::getline(in, num)) throw DataFormatException("ожидался номер кредитного счета");
    if (!std::getline(in, own)) throw DataFormatException("ожидался владелец кредитного счета");
    if (!(in >> bal)) throw DataFormatException("ожидался баланс кредитного счета");
    if (!(in >> rate)) throw DataFormatException("ожидалась ставка кредитного счета");
    if (!(in >> limit)) throw DataFormatException("ожидался кредитный лимит");
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try {
        setAccountNumber(stripCR(num));
        setOwner(stripCR(own));
        setInterestRate(rate);
        setCreditLimit(limit);
        setBalance(bal);
    } catch (const std::exception& e) {
        throw DataFormatException(e.what());
    }
}

double CreditAccount::calculateAnnualDebtInterest() const {
    return balance < 0.0 ? (-balance * interestRate / 100.0) : 0.0;
}

double CreditAccount::getAvailableCredit() const {
    return balance + creditLimit;
}
