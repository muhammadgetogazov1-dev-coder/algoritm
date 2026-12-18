#include "CheckingAccount.h"
#include "BankExceptions.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

CheckingAccount::CheckingAccount()
    : BankAccount(), interestRate(0.5), monthlyFee(0.0) {}

CheckingAccount::CheckingAccount(const std::string& number, const std::string& owner,
                                 double balance, double rate, double fee)
    : BankAccount(number, owner, balance) {
    setInterestRate(rate);
    setMonthlyFee(fee);
    setBalance(balance);
}

double CheckingAccount::getMonthlyFee() const { return monthlyFee; }

void CheckingAccount::setInterestRate(double rate) {
    if (rate < 0.0 || rate > 15.0) {
        throw std::out_of_range("Процентная ставка расчетного счета должна быть от 0.0 до 15.0%");
    }
    interestRate = rate;
}

void CheckingAccount::setMonthlyFee(double fee) {
    if (fee < 0.0 || fee > 50000.0) {
        throw std::out_of_range("Ежемесячная комиссия должна быть от 0.00 до 50000.00 руб.");
    }
    monthlyFee = fee;
}

double CheckingAccount::getInterestRate() const { return interestRate; }
std::string CheckingAccount::getType() const { return "Расчетный"; }
std::string CheckingAccount::getTypeTag() const { return "Checking"; }

double CheckingAccount::calculateAnnualProjection() const {
    return balance * (interestRate / 100.0) - monthlyFee * 12.0;
}

void CheckingAccount::printInfo() const {
    std::ios::fmtflags flags = std::cout.flags();
    std::streamsize prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2)
              << "[Расчетный]      №" << accountNumber
              << " | Владелец: " << owner
              << " | Баланс: " << balance << " руб."
              << " | Ставка: " << interestRate << "%"
              << " | Комиссия/мес: " << monthlyFee << " руб."
              << " | Итог/год: " << calculateAnnualProjection() << " руб." << std::endl;
    std::cout.flags(flags);
    std::cout.precision(prec);
}

void CheckingAccount::saveToFile(std::ofstream& out) const {
    std::ios::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();
    out << std::fixed << std::setprecision(2)
        << getTypeTag() << '\n'
        << accountNumber << '\n'
        << owner << '\n'
        << balance << '\n'
        << interestRate << '\n'
        << monthlyFee << '\n';
    out.flags(flags);
    out.precision(prec);
}

void CheckingAccount::loadFromFile(std::ifstream& in) {
    std::string num, own;
    double bal = 0.0, rate = 0.0, fee = 0.0;

    if (!std::getline(in, num)) throw DataFormatException("ожидался номер расчетного счета");
    if (!std::getline(in, own)) throw DataFormatException("ожидался владелец расчетного счета");
    if (!(in >> bal)) throw DataFormatException("ожидался баланс расчетного счета");
    if (!(in >> rate)) throw DataFormatException("ожидалась ставка расчетного счета");
    if (!(in >> fee)) throw DataFormatException("ожидалась ежемесячная комиссия");
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try {
        setAccountNumber(stripCR(num));
        setOwner(stripCR(own));
        setInterestRate(rate);
        setMonthlyFee(fee);
        setBalance(bal);
    } catch (const std::exception& e) {
        throw DataFormatException(e.what());
    }
}

void CheckingAccount::chargeMonthlyFee() {
    if (monthlyFee > balance) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2)
            << "на расчетном счете " << accountNumber << " недостаточно средств для списания комиссии "
            << monthlyFee << " руб.";
        throw InsufficientFundsException(oss.str());
    }
    balance -= monthlyFee;
}
