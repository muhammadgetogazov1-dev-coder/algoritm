#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "BankAccount.h"

// Сберегательный счет с процентной ставкой и неснижаемым остатком
class SavingsAccount : public BankAccount {
private:
    double interestRate;
    double minBalance;

public:
    SavingsAccount();
    SavingsAccount(const std::string& number, const std::string& owner,
                   double balance, double interestRate, double minBalance);

    double getMinBalance() const;
    void setInterestRate(double rate);
    void setMinBalance(double minBalance);

    double getInterestRate() const override;
    std::string getType() const override;
    std::string getTypeTag() const override;
    double calculateAnnualProjection() const override;
    void withdraw(double amount) override;
    void printInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    // Начисляет годовые проценты на текущий баланс и возвращает начисленную сумму
    double applyInterest();
};

#endif
