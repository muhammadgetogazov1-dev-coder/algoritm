#ifndef CHECKING_ACCOUNT_H
#define CHECKING_ACCOUNT_H

#include "BankAccount.h"

// Расчетный счет с ежемесячной комиссией за обслуживание
class CheckingAccount : public BankAccount {
private:
    double interestRate;
    double monthlyFee;

public:
    CheckingAccount();
    CheckingAccount(const std::string& number, const std::string& owner,
                    double balance, double interestRate, double monthlyFee);

    double getMonthlyFee() const;
    void setInterestRate(double rate);
    void setMonthlyFee(double fee);

    double getInterestRate() const override;
    std::string getType() const override;
    std::string getTypeTag() const override;
    double calculateAnnualProjection() const override;
    void printInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    // Списывает ежемесячную комиссию за обслуживание
    void chargeMonthlyFee();
};

#endif
