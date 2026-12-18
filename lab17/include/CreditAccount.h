#ifndef CREDIT_ACCOUNT_H
#define CREDIT_ACCOUNT_H

#include "BankAccount.h"

// Кредитный счет с возобновляемым лимитом овердрафта
class CreditAccount : public BankAccount {
private:
    double interestRate;
    double creditLimit;

public:
    CreditAccount();
    CreditAccount(const std::string& number, const std::string& owner,
                  double balance, double interestRate, double creditLimit);

    double getCreditLimit() const;
    void setBalance(double balance) override;
    void setInterestRate(double rate);
    void setCreditLimit(double limit);

    double getInterestRate() const override;
    std::string getType() const override;
    std::string getTypeTag() const override;
    double calculateAnnualProjection() const override;
    void withdraw(double amount) override;
    void printInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    // Годовая переплата по текущей задолженности
    double calculateAnnualDebtInterest() const;
    // Остаток доступного кредитного лимита
    double getAvailableCredit() const;
};

#endif
