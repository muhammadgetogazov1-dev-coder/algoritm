#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <fstream>
#include <string>

// Базовый абстрактный класс для всех типов банковских счетов
class BankAccount {
protected:
    std::string accountNumber;
    std::string owner;
    double balance;

public:
    BankAccount();
    BankAccount(const std::string& number, const std::string& owner, double balance);
    virtual ~BankAccount() = default;

    std::string getAccountNumber() const;
    std::string getOwner() const;
    double getBalance() const;

    void setAccountNumber(const std::string& number);
    void setOwner(const std::string& owner);
    virtual void setBalance(double balance);

    virtual double getInterestRate() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string getTypeTag() const = 0;
    virtual double calculateAnnualProjection() const = 0;
    virtual void printInfo() const = 0;

    virtual void saveToFile(std::ofstream& out) const = 0;
    virtual void loadFromFile(std::ifstream& in) = 0;

    virtual void deposit(double amount);
    virtual void withdraw(double amount);
    virtual bool hasDebt() const;

    static std::string stripCR(std::string s);
};

#endif
