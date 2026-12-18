# Лабораторная работа №17: Реализация мини-проекта с использованием алгоритмов и структур данных

Дисциплина: Алгоритмы и структуры данных (семестр 3)  
Студент: Гетогазов Мухаммад Умарович  
Группа: ПИЖ-б-о-25-2(1)  
Вариант: 6 ("Банковские счета")  
Язык и компилятор: C++17, MinGW `g++`  

---

## Содержание
1. [Цель работы](#цель-работы)
2. [Теоретическая часть](#теоретическая-часть)
3. [Постановка задачи](#постановка-задачи)
4. [Диаграмма классов UML](#диаграмма-классов-uml)
5. [Структура папки и сборка](#структура-папки-и-сборка)
6. [Листинги программ](#листинги-программ)
7. [Результаты работы](#результаты-работы)
8. [Анализ использования исключений](#анализ-использования-исключений)
9. [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)
10. [Выводы](#выводы)

---

## Цель работы

Разработать консольную мини-систему учета и управления банковскими счетами (вариант 6) с применением объектно-ориентированной иерархии классов и полиморфизма, контейнеров и алгоритмов STL (`std::vector`, `std::map`, `std::set`, `std::sort`, `std::find_if`, `std::any_of`), текстовой сериализации/десериализации и обработки исключительных ситуаций (`try-catch-throw`, стандартные и пользовательские классы исключений).

---

## Теоретическая часть

**Сериализация** переводит состояние объектов из оперативной памяти в формат, пригодный для записи в файл или передачи между программами. Восстановление объектов из сохраненного представления называется **десериализацией**.

| Способ | Описание | Сложность реализации | Читаемость файла |
| :--- | :--- | :--- | :--- |
| Текстовый | Поля записываются в текстовом виде построчно или в CSV/JSON/XML | Средняя | Высокая |
| Бинарный | Прямая запись байтов памяти через `write`/`read` | Низкая | Отсутствует |
| Сторонние библиотеки | `Boost.Serialization`, `Protobuf`, `nlohmann/json` | Высокая | Зависит от формата |

В данной работе используется **текстовая полиморфная сериализация**: перед данными каждой записи пишется строковый тег типа (`Savings`, `Checking` или `Credit`). При чтении программа считывает тег, создает нужный производный класс через `std::make_unique` и вызывает виртуальный метод `loadFromFile()`.

**Обработка исключений** в C++ отделяет код обнаружения ошибки от кода ее обработки при помощи блоков `try`, генерации `throw` и обработчиков `catch`:

| Класс исключения | Заголовок | Назначение |
| :--- | :--- | :--- |
| `std::exception` | `<exception>` | Базовый класс стандартных исключений |
| `std::runtime_error` | `<stdexcept>` | Ошибки времени выполнения (работа с файлами, внешние сбои) |
| `std::logic_error` | `<stdexcept>` | Нарушения логики и предусловий (обращение к пустой коллекции) |
| `std::invalid_argument` | `<stdexcept>` | Некорректные аргументы (пустая строка, пробелы в номере, нечисловой ввод) |
| `std::out_of_range` | `<stdexcept>` | Выход индекса или числового параметра за допустимые границы |
| `std::bad_alloc` | `<new>` | Сбой выделения динамической памяти |

В проекте определена собственная иерархия исключений предметной области: базовый класс `BankException : public std::runtime_error` и три производных класса `FileIOException`, `DataFormatException` и `InsufficientFundsException`.

---

## Постановка задачи

Вариант 6 ("Банковские счета"):

1. Построить иерархию классов: абстрактный базовый класс `BankAccount` (поля `accountNumber`, `owner`, `balance`, виртуальный деструктор, чисто виртуальные методы `getInterestRate()`, `getType()`, `getTypeTag()`, `calculateAnnualProjection()`, `printInfo()`, `saveToFile()`, `loadFromFile()`) и три производных класса: `SavingsAccount` (сберегательный счет с неснижаемым остатком), `CheckingAccount` (расчетный счет с ежемесячной комиссией) и `CreditAccount` (кредитный счет с лимитом овердрафта).
2. Реализовать класс-контейнер `BankSystem` на базе `std::vector<std::unique_ptr<BankAccount>>`, поддерживающий открытие счетов, пополнение и снятие средств, удаление (по индексу и по номеру), просмотр всех счетов, сводную статистику по типам через `std::map`, сортировку по балансу, процентной ставке и номеру счета (`std::sort`), а также поиск по номеру счета и ФИО владельца.
3. Реализовать сохранение и загрузку базы счетов в текстовый файл `data/accounts.txt` со строгой гарантией безопасности исключений при чтении (разбор во временный вектор с проверкой уникальности номеров счетов через `std::set`).
4. Обеспечить перехват всех обязательных исключительных ситуаций: ошибки открытия/записи файла, поврежденный формат данных, нечисловой или внедиапазонный ввод, снятие средств сверх допустимого остатка, удаление по несуществующему индексу или номеру, операции над пустой коллекцией.
5. Реализовать консольное меню для работы со всеми возможностями системы.

---

## Диаграмма классов UML

```mermaid
classDiagram
    class BankAccount {
        <<abstract>>
        #string accountNumber
        #string owner
        #double balance
        +BankAccount()
        +BankAccount(number, owner, balance)
        +virtual ~BankAccount()
        +setAccountNumber(number)
        +setOwner(owner)
        +virtual setBalance(balance)
        +virtual double getInterestRate()*
        +virtual string getType()*
        +virtual string getTypeTag()*
        +virtual double calculateAnnualProjection()*
        +virtual void printInfo()*
        +virtual void saveToFile(out)*
        +virtual void loadFromFile(in)*
        +virtual void deposit(amount)
        +virtual void withdraw(amount)
        +virtual bool hasDebt()
    }

    class SavingsAccount {
        -double interestRate
        -double minBalance
        +getInterestRate()
        +getType()
        +getTypeTag()
        +calculateAnnualProjection()
        +withdraw(amount)
        +printInfo()
        +saveToFile(out)
        +loadFromFile(in)
        +applyInterest()
    }

    class CheckingAccount {
        -double interestRate
        -double monthlyFee
        +getInterestRate()
        +getType()
        +getTypeTag()
        +calculateAnnualProjection()
        +printInfo()
        +saveToFile(out)
        +loadFromFile(in)
        +chargeMonthlyFee()
    }

    class CreditAccount {
        -double interestRate
        -double creditLimit
        +setBalance(balance)
        +getInterestRate()
        +getType()
        +getTypeTag()
        +calculateAnnualProjection()
        +withdraw(amount)
        +printInfo()
        +saveToFile(out)
        +loadFromFile(in)
        +calculateAnnualDebtInterest()
        +getAvailableCredit()
    }

    class BankSystem {
        -vector~unique_ptr~BankAccount~~ accounts
        +addAccount(acc)
        +removeByIndex(index)
        +removeByNumber(number)
        +showAll()
        +showStats()
        +depositToAccount(number, amount)
        +withdrawFromAccount(number, amount)
        +sortByBalance()
        +sortByInterestRate()
        +sortByNumber()
        +findByNumber(query)
        +findByOwner(ownerQuery)
        +saveToFile(filename)
        +loadFromFile(filename)
    }

    class BankException {
        +BankException(msg)
    }
    class FileIOException {
        +FileIOException(filename, operation)
    }
    class DataFormatException {
        +DataFormatException(details)
    }
    class InsufficientFundsException {
        +InsufficientFundsException(details)
    }

    BankAccount <|-- SavingsAccount
    BankAccount <|-- CheckingAccount
    BankAccount <|-- CreditAccount
    BankSystem *-- BankAccount : owns via unique_ptr
    BankException <|-- FileIOException
    BankException <|-- DataFormatException
    BankException <|-- InsufficientFundsException
    BankSystem ..> BankException : throws
    BankAccount ..> InsufficientFundsException : throws
```

---

## Структура папки и сборка

```text
lab17/
├── include/
│   ├── BankExceptions.h   # Иерархия исключений банковской системы
│   ├── BankAccount.h      # Абстрактный базовый класс счета
│   ├── SavingsAccount.h   # Сберегательный счет
│   ├── CheckingAccount.h  # Расчетный счет
│   ├── CreditAccount.h    # Кредитный счет
│   └── BankSystem.h       # Контейнер счетов (STL, сортировка, поиск, файлы)
├── src/
│   ├── BankAccount.cpp
│   ├── SavingsAccount.cpp
│   ├── CheckingAccount.cpp
│   ├── CreditAccount.cpp
│   ├── BankSystem.cpp
│   └── main.cpp           # Консольное меню и валидация ввода
├── data/
│   └── accounts.txt       # Начальная база счетов (6 записей)
└── README.md              # Отчет по лабораторной работе
```

Компиляция и запуск в PowerShell (MinGW `g++`):

```powershell
g++ -Wall -Wextra -Werror -std=c++17 -Iinclude src/BankAccount.cpp src/SavingsAccount.cpp src/CheckingAccount.cpp src/CreditAccount.cpp src/BankSystem.cpp src/main.cpp -o bank_app.exe
.\bank_app.exe
```

Проект компилируется с флагами `-Wall -Wextra -Werror` без единого предупреждения.

---

## Листинги программ

### Исключения (`include/BankExceptions.h`)

```cpp
#ifndef BANK_EXCEPTIONS_H
#define BANK_EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Базовое исключение предметной области банковской системы
class BankException : public std::runtime_error {
public:
    explicit BankException(const std::string& msg) : std::runtime_error(msg) {}
};

// Ошибка открытия или ввода-вывода при работе с файлом
class FileIOException : public BankException {
public:
    explicit FileIOException(const std::string& filename, const std::string& operation = "открытия")
        : BankException("Ошибка " + operation + " файла \"" + filename + "\"") {}
};

// Ошибка структуры или некорректных значений при десериализации
class DataFormatException : public BankException {
public:
    explicit DataFormatException(const std::string& details)
        : BankException("Неверный формат данных в файле: " + details) {}
};

// Ошибка при попытке снять или списать сумму сверх доступного лимита
class InsufficientFundsException : public BankException {
public:
    explicit InsufficientFundsException(const std::string& details)
        : BankException("Недостаточно средств: " + details) {}
};

#endif
```

### Базовый класс (`include/BankAccount.h`, `src/BankAccount.cpp`)

`include/BankAccount.h`:

```cpp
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
```

`src/BankAccount.cpp`:

```cpp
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
```

### Сберегательный счет (`include/SavingsAccount.h`, `src/SavingsAccount.cpp`)

`include/SavingsAccount.h`:

```cpp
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
```

`src/SavingsAccount.cpp`:

```cpp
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
```

### Расчетный счет (`include/CheckingAccount.h`, `src/CheckingAccount.cpp`)

`include/CheckingAccount.h`:

```cpp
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
```

`src/CheckingAccount.cpp`:

```cpp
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
```

### Кредитный счет (`include/CreditAccount.h`, `src/CreditAccount.cpp`)

`include/CreditAccount.h`:

```cpp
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
```

`src/CreditAccount.cpp`:

```cpp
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
```

### Контейнер `BankSystem` (`include/BankSystem.h`, `src/BankSystem.cpp`)

`include/BankSystem.h`:

```cpp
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
```

`src/BankSystem.cpp`:

```cpp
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
```

### Главная программа (`src/main.cpp`)

```cpp
#include "BankAccount.h"
#include "BankExceptions.h"
#include "BankSystem.h"
#include "CheckingAccount.h"
#include "CreditAccount.h"
#include "SavingsAccount.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <windows.h>

using namespace std;

// Чтение целого числа в заданном диапазоне с повторным запросом при ошибке
int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            throw runtime_error("Достигнут конец входного потока");
        }
        line = BankAccount::stripCR(line);

        try {
            if (line.empty()) {
                throw invalid_argument("Ввод не может быть пустым");
            }
            size_t pos = 0;
            int value = stoi(line, &pos);
            while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
                ++pos;
            }
            if (pos != line.size()) {
                throw invalid_argument("Введено не целое число");
            }
            if (value < minVal || value > maxVal) {
                throw out_of_range("Число должно быть от " + to_string(minVal) +
                                   " до " + to_string(maxVal));
            }
            return value;
        } catch (const invalid_argument& e) {
            cout << "Ошибка ввода (invalid_argument): " << e.what() << ". Повторите ввод." << endl;
        } catch (const out_of_range& e) {
            cout << "Ошибка диапазона (out_of_range): " << e.what() << ". Повторите ввод." << endl;
        }
    }
}

// Чтение вещественного числа в заданном диапазоне (поддержка запятой и точки)
double readDouble(const string& prompt, double minVal, double maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            throw runtime_error("Достигнут конец входного потока");
        }
        line = BankAccount::stripCR(line);
        for (char& ch : line) {
            if (ch == ',') ch = '.';
        }

        try {
            if (line.empty()) {
                throw invalid_argument("Ввод не может быть пустым");
            }
            size_t pos = 0;
            double value = stod(line, &pos);
            while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
                ++pos;
            }
            if (pos != line.size()) {
                throw invalid_argument("Введено некорректное число");
            }
            if (value < minVal || value > maxVal) {
                throw out_of_range("Значение должно быть от " + to_string(minVal) +
                                   " до " + to_string(maxVal));
            }
            return value;
        } catch (const invalid_argument& e) {
            cout << "Ошибка ввода (invalid_argument): " << e.what() << ". Повторите ввод." << endl;
        } catch (const out_of_range& e) {
            cout << "Ошибка диапазона (out_of_range): " << e.what() << ". Повторите ввод." << endl;
        }
    }
}

string readNonEmptyLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            throw runtime_error("Достигнут конец входного потока");
        }
        line = BankAccount::stripCR(line);
        try {
            if (line.empty()) {
                throw invalid_argument("Строка не может быть пустой");
            }
            return line;
        } catch (const invalid_argument& e) {
            cout << "Ошибка ввода (invalid_argument): " << e.what() << ". Повторите ввод." << endl;
        }
    }
}

string readAccountNumber(const string& prompt) {
    while (true) {
        string num = readNonEmptyLine(prompt);
        try {
            bool hasSpace = any_of(num.begin(), num.end(),
                [](unsigned char ch) { return isspace(ch) != 0; });
            if (hasSpace) {
                throw invalid_argument("Номер счета не должен содержать пробелы");
            }
            return num;
        } catch (const invalid_argument& e) {
            cout << "Ошибка ввода (invalid_argument): " << e.what() << ". Повторите ввод." << endl;
        }
    }
}

void showMenu() {
    cout << "\n========================================\n"
         << "    СИСТЕМА УПРАВЛЕНИЯ БАНКОВСКИМИ СЧЕТАМИ\n"
         << "========================================\n"
         << " 1. Открыть сберегательный счет\n"
         << " 2. Открыть расчетный счет\n"
         << " 3. Открыть кредитный счет\n"
         << " 4. Показать все счета\n"
         << " 5. Статистика (STL map)\n"
         << " 6. Пополнить счет\n"
         << " 7. Снять средства со счета\n"
         << " 8. Удалить счет по индексу\n"
         << " 9. Удалить счет по номеру\n"
         << "10. Сортировать по балансу\n"
         << "11. Сортировать по процентной ставке\n"
         << "12. Сортировать по номеру счета\n"
         << "13. Найти счет по номеру\n"
         << "14. Найти счета по владельцу\n"
         << "15. Сохранить в файл\n"
         << "16. Загрузить из файла\n"
         << "17. Очистить базу счетов\n"
         << " 0. Выход\n"
         << "----------------------------------------" << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // включаем UTF-8 в консоли Windows
    SetConsoleCP(CP_UTF8);

    BankSystem bank;
    cout << "Добро пожаловать в систему управления банковскими счетами!" << endl;

    while (true) {
        showMenu();
        int choice = 0;
        try {
            choice = readInt("Выберите действие (0-17): ", 0, 17);
        } catch (const runtime_error&) {
            cout << "\nЗавершение работы (ввод закрыт)." << endl;
            break;
        }

        if (choice == 0) {
            cout << "До свидания!" << endl;
            break;
        }

        try {
            switch (choice) {
                case 1: {
                    string number = readAccountNumber("Номер счета: ");
                    string owner = readNonEmptyLine("Владелец счета: ");
                    double minBal = readDouble("Неснижаемый остаток (0-1000000000): ", 0.0, 1e9);
                    double balance = readDouble("Начальный баланс (>=" + to_string(minBal) + "): ", minBal, 1e12);
                    double rate = readDouble("Процентная ставка (0.1-50.0%): ", 0.1, 50.0);
                    bank.addAccount(make_unique<SavingsAccount>(number, owner, balance, rate, minBal));
                    cout << "Сберегательный счет открыт." << endl;
                    break;
                }
                case 2: {
                    string number = readAccountNumber("Номер счета: ");
                    string owner = readNonEmptyLine("Владелец счета: ");
                    double balance = readDouble("Начальный баланс (0-1000000000000): ", 0.0, 1e12);
                    double rate = readDouble("Процентная ставка (0.0-15.0%): ", 0.0, 15.0);
                    double fee = readDouble("Ежемесячная комиссия (0-50000): ", 0.0, 50000.0);
                    bank.addAccount(make_unique<CheckingAccount>(number, owner, balance, rate, fee));
                    cout << "Расчетный счет открыт." << endl;
                    break;
                }
                case 3: {
                    string number = readAccountNumber("Номер счета: ");
                    string owner = readNonEmptyLine("Владелец счета: ");
                    double limit = readDouble("Кредитный лимит (1000-100000000): ", 1000.0, 1e8);
                    double balance = readDouble("Начальный баланс (-лимит..1e12): ", -limit, 1e12);
                    double rate = readDouble("Процентная ставка (1.0-60.0%): ", 1.0, 60.0);
                    bank.addAccount(make_unique<CreditAccount>(number, owner, balance, rate, limit));
                    cout << "Кредитный счет открыт." << endl;
                    break;
                }
                case 4:
                    bank.showAll();
                    break;
                case 5:
                    bank.showStats();
                    break;
                case 6: {
                    if (bank.isEmpty()) {
                        bank.depositToAccount("", 1.0); // спровоцирует logic_error
                    } else {
                        string number = readAccountNumber("Номер счета для пополнения: ");
                        double amount = readDouble("Сумма пополнения (>0): ", 0.01, 1e12);
                        bank.depositToAccount(number, amount);
                    }
                    break;
                }
                case 7: {
                    if (bank.isEmpty()) {
                        bank.withdrawFromAccount("", 1.0); // спровоцирует logic_error
                    } else {
                        string number = readAccountNumber("Номер счета для снятия: ");
                        double amount = readDouble("Сумма снятия (>0): ", 0.01, 1e12);
                        bank.withdrawFromAccount(number, amount);
                    }
                    break;
                }
                case 8: {
                    if (bank.isEmpty()) {
                        bank.removeByIndex(0); // спровоцирует logic_error
                    } else {
                        int idx = readInt("Индекс счета для удаления (0-" + to_string(bank.getSize() - 1) + "): ",
                                          numeric_limits<int>::min(), numeric_limits<int>::max());
                        bank.removeByIndex(idx);
                    }
                    break;
                }
                case 9: {
                    string number = readAccountNumber("Номер счета для удаления: ");
                    bank.removeByNumber(number);
                    break;
                }
                case 10:
                    bank.sortByBalance();
                    break;
                case 11:
                    bank.sortByInterestRate();
                    break;
                case 12:
                    bank.sortByNumber();
                    break;
                case 13: {
                    string query = readNonEmptyLine("Введите номер счета (или его часть): ");
                    bank.findByNumber(query);
                    break;
                }
                case 14: {
                    string ownerQuery = readNonEmptyLine("Введите ФИО владельца (или его часть): ");
                    bank.findByOwner(ownerQuery);
                    break;
                }
                case 15: {
                    string path = readNonEmptyLine("Путь к файлу для сохранения: ");
                    try {
                        bank.saveToFile(path);
                    } catch (const runtime_error& e) {
                        cout << "Ошибка сохранения (runtime_error): " << e.what() << endl;
                        string retryPath = readNonEmptyLine("Введите другое имя файла: ");
                        bank.saveToFile(retryPath);
                    }
                    break;
                }
                case 16: {
                    string path = readNonEmptyLine("Путь к файлу для загрузки: ");
                    bank.loadFromFile(path);
                    break;
                }
                case 17:
                    bank.clear();
                    cout << "База счетов очищена." << endl;
                    break;
            }
        } catch (const FileIOException& e) {
            cout << "Ошибка файла (FileIOException): " << e.what() << endl;
        } catch (const DataFormatException& e) {
            cout << "Ошибка формата (DataFormatException): " << e.what() << endl;
        } catch (const InsufficientFundsException& e) {
            cout << "Недостаточно средств (InsufficientFundsException): " << e.what() << endl;
        } catch (const out_of_range& e) {
            cout << "Ошибка диапазона (out_of_range): " << e.what() << endl;
        } catch (const invalid_argument& e) {
            cout << "Некорректный аргумент (invalid_argument): " << e.what() << endl;
        } catch (const logic_error& e) {
            cout << "Логическая ошибка (logic_error): " << e.what() << endl;
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }

    return 0;
}
```

### Тестовый файл данных (`data/accounts.txt`)

```text
6
Savings
408178100001
Иванов Алексей Сергеевич
250000.00
14.50
10000.00
Checking
407028100015
Петрова Марина Дмитриевна
84500.50
1.50
290.00
Credit
455078100009
Соколов Денис Викторович
-42000.00
24.90
150000.00
Savings
408178100042
Петрова Марина Дмитриевна
510000.00
16.00
50000.00
Checking
407028100003
Кузнецов Артем Олегович
19200.00
0.50
0.00
Credit
455078100027
Морозова Елена Павловна
12500.00
19.90
200000.00
```

---

## Результаты работы

Ниже приведены фрагменты реального прогона `bank_app.exe` с проверкой загрузки из файла, просмотра и статистики, добавления нового счета с ошибками ввода, пополнения, попытки превысить лимит снятия, трех сортировок, поиска по номеру и владельцу, удаления и сохранения в файл (повторяющийся вывод списка пунктов меню сокращен):

```text
Добро пожаловать в систему управления банковскими счетами!

Выберите действие (0-17): 4
Логическая ошибка (logic_error): База счетов пуста - невозможно выполнить операцию (просмотр списка счетов)

Выберите действие (0-17): 16
Путь к файлу для загрузки: data/missing.txt
Ошибка файла (FileIOException): Ошибка открытия для чтения файла "data/missing.txt"

Выберите действие (0-17): 16
Путь к файлу для загрузки: data/accounts.txt
Загружено счетов: 6 <- data/accounts.txt

Выберите действие (0-17): 4
=== Список банковских счетов (6) ===
0. [Сберегательный] №408178100001 | Владелец: Иванов Алексей Сергеевич | Баланс: 250000.00 руб. | Ставка: 14.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +36250.00 руб.
1. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.
2. [Кредитный]      №455078100009 | Владелец: Соколов Денис Викторович | Баланс: -42000.00 руб. | Ставка: 24.90% | Лимит: 150000.00 руб. | Доступно: 108000.00 руб.
3. [Сберегательный] №408178100042 | Владелец: Петрова Марина Дмитриевна | Баланс: 510000.00 руб. | Ставка: 16.00% | Несниж. остаток: 50000.00 руб. | Доход/год: +81600.00 руб.
4. [Расчетный]      №407028100003 | Владелец: Кузнецов Артем Олегович | Баланс: 19200.00 руб. | Ставка: 0.50% | Комиссия/мес: 0.00 руб. | Итог/год: 96.00 руб.
5. [Кредитный]      №455078100027 | Владелец: Морозова Елена Павловна | Баланс: 12500.00 руб. | Ставка: 19.90% | Лимит: 200000.00 руб. | Доступно: 212500.00 руб.

Выберите действие (0-17): 5
=== Статистика банковской системы ===
Всего счетов: 6
Счетов с задолженностью: 1
Суммарный баланс по всем счетам: 834200.50 руб.
По типам счетов:
  Кредитный: 2 шт., сумма: -29500.00 руб.
  Расчетный: 2 шт., сумма: 103700.50 руб.
  Сберегательный: 2 шт., сумма: 760000.00 руб.

Выберите действие (0-17): 1
Номер счета: 408178100099
Владелец счета: Гетогазов Мухаммад Умарович
Неснижаемый остаток (0-1000000000): abc
Ошибка ввода (invalid_argument): stod. Повторите ввод.
Неснижаемый остаток (0-1000000000): 10000
Начальный баланс (>=10000.000000): 120000
Процентная ставка (0.1-50.0%): 99
Ошибка диапазона (out_of_range): Значение должно быть от 0.100000 до 50.000000. Повторите ввод.
Процентная ставка (0.1-50.0%): 12.5
Сберегательный счет открыт.

Выберите действие (0-17): 6
Номер счета для пополнения: 408178100099
Сумма пополнения (>0): 30000
Счет №408178100099 пополнен. Новый баланс: 150000.00 руб.

Выберите действие (0-17): 7
Номер счета для снятия: 408178100099
Сумма снятия (>0): 145000
Недостаточно средств (InsufficientFundsException): Недостаточно средств: на счете 408178100099 нельзя опуститься ниже неснижаемого остатка 10000.00 руб. (доступно к снятию 140000.00 руб.)

Выберите действие (0-17): 7
Номер счета для снятия: 408178100099
Сумма снятия (>0): 25000
Со счета №408178100099 сняты средства. Новый баланс: 125000.00 руб.

Выберите действие (0-17): 10
Счета отсортированы по балансу (по возрастанию).

=== Список банковских счетов (7) ===
0. [Кредитный]      №455078100009 | Владелец: Соколов Денис Викторович | Баланс: -42000.00 руб. | Ставка: 24.90% | Лимит: 150000.00 руб. | Доступно: 108000.00 руб.
1. [Кредитный]      №455078100027 | Владелец: Морозова Елена Павловна | Баланс: 12500.00 руб. | Ставка: 19.90% | Лимит: 200000.00 руб. | Доступно: 212500.00 руб.
2. [Расчетный]      №407028100003 | Владелец: Кузнецов Артем Олегович | Баланс: 19200.00 руб. | Ставка: 0.50% | Комиссия/мес: 0.00 руб. | Итог/год: 96.00 руб.
3. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.
4. [Сберегательный] №408178100099 | Владелец: Гетогазов Мухаммад Умарович | Баланс: 125000.00 руб. | Ставка: 12.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +15625.00 руб.
5. [Сберегательный] №408178100001 | Владелец: Иванов Алексей Сергеевич | Баланс: 250000.00 руб. | Ставка: 14.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +36250.00 руб.
6. [Сберегательный] №408178100042 | Владелец: Петрова Марина Дмитриевна | Баланс: 510000.00 руб. | Ставка: 16.00% | Несниж. остаток: 50000.00 руб. | Доход/год: +81600.00 руб.

Выберите действие (0-17): 11
Счета отсортированы по процентной ставке (по возрастанию).

=== Список банковских счетов (7) ===
0. [Расчетный]      №407028100003 | Владелец: Кузнецов Артем Олегович | Баланс: 19200.00 руб. | Ставка: 0.50% | Комиссия/мес: 0.00 руб. | Итог/год: 96.00 руб.
1. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.
2. [Сберегательный] №408178100099 | Владелец: Гетогазов Мухаммад Умарович | Баланс: 125000.00 руб. | Ставка: 12.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +15625.00 руб.
3. [Сберегательный] №408178100001 | Владелец: Иванов Алексей Сергеевич | Баланс: 250000.00 руб. | Ставка: 14.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +36250.00 руб.
4. [Сберегательный] №408178100042 | Владелец: Петрова Марина Дмитриевна | Баланс: 510000.00 руб. | Ставка: 16.00% | Несниж. остаток: 50000.00 руб. | Доход/год: +81600.00 руб.
5. [Кредитный]      №455078100027 | Владелец: Морозова Елена Павловна | Баланс: 12500.00 руб. | Ставка: 19.90% | Лимит: 200000.00 руб. | Доступно: 212500.00 руб.
6. [Кредитный]      №455078100009 | Владелец: Соколов Денис Викторович | Баланс: -42000.00 руб. | Ставка: 24.90% | Лимит: 150000.00 руб. | Доступно: 108000.00 руб.

Выберите действие (0-17): 12
Счета отсортированы по номеру счета.

=== Список банковских счетов (7) ===
0. [Расчетный]      №407028100003 | Владелец: Кузнецов Артем Олегович | Баланс: 19200.00 руб. | Ставка: 0.50% | Комиссия/мес: 0.00 руб. | Итог/год: 96.00 руб.
1. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.
2. [Сберегательный] №408178100001 | Владелец: Иванов Алексей Сергеевич | Баланс: 250000.00 руб. | Ставка: 14.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +36250.00 руб.
3. [Сберегательный] №408178100042 | Владелец: Петрова Марина Дмитриевна | Баланс: 510000.00 руб. | Ставка: 16.00% | Несниж. остаток: 50000.00 руб. | Доход/год: +81600.00 руб.
4. [Сберегательный] №408178100099 | Владелец: Гетогазов Мухаммад Умарович | Баланс: 125000.00 руб. | Ставка: 12.50% | Несниж. остаток: 10000.00 руб. | Доход/год: +15625.00 руб.
5. [Кредитный]      №455078100009 | Владелец: Соколов Денис Викторович | Баланс: -42000.00 руб. | Ставка: 24.90% | Лимит: 150000.00 руб. | Доступно: 108000.00 руб.
6. [Кредитный]      №455078100027 | Владелец: Морозова Елена Павловна | Баланс: 12500.00 руб. | Ставка: 19.90% | Лимит: 200000.00 руб. | Доступно: 212500.00 руб.

Выберите действие (0-17): 13
Введите номер счета (или его часть): 40702

Результаты поиска по номеру "40702":
0. [Расчетный]      №407028100003 | Владелец: Кузнецов Артем Олегович | Баланс: 19200.00 руб. | Ставка: 0.50% | Комиссия/мес: 0.00 руб. | Итог/год: 96.00 руб.
1. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.

Выберите действие (0-17): 14
Введите ФИО владельца (или его часть): Петрова

Результаты поиска по владельцу "Петрова":
1. [Расчетный]      №407028100015 | Владелец: Петрова Марина Дмитриевна | Баланс: 84500.50 руб. | Ставка: 1.50% | Комиссия/мес: 290.00 руб. | Итог/год: -2212.49 руб.
3. [Сберегательный] №408178100042 | Владелец: Петрова Марина Дмитриевна | Баланс: 510000.00 руб. | Ставка: 16.00% | Несниж. остаток: 50000.00 руб. | Доход/год: +81600.00 руб.

Выберите действие (0-17): 8
Индекс счета для удаления (0-6): 99
Ошибка диапазона (out_of_range): Индекс 99 вне диапазона (0-6)

Выберите действие (0-17): 8
Индекс счета для удаления (0-6): 0
Счет №407028100003 удален.

Выберите действие (0-17): 9
Номер счета для удаления: 000000000000
Ошибка диапазона (out_of_range): Счет с номером "000000000000" не найден

Выберите действие (0-17): 15
Путь к файлу для сохранения: no_dir/out.txt
Ошибка сохранения (runtime_error): Ошибка открытия для записи файла "no_dir/out.txt"
Введите другое имя файла: data/_tmp_saved.txt
Сохранено счетов: 6 -> data/_tmp_saved.txt

Выберите действие (0-17): 17
База счетов очищена.

Выберите действие (0-17): 16
Путь к файлу для загрузки: data/_tmp_saved.txt
Загружено счетов: 6 <- data/_tmp_saved.txt

Выберите действие (0-17): 0
До свидания!
```

Отдельная проверка файла с неизвестным тегом типа `DepositBox` подтвердила перехват `DataFormatException`:

```text
Выберите действие (0-17): Путь к файлу для загрузки: Ошибка формата (DataFormatException): Неверный формат данных в файле: неизвестный тип счета "DepositBox"
```

---

## Анализ использования исключений

| № | Ситуация в программе | Место генерации | Тип исключения | Обработка в программе |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Файл не открылся при загрузке | `BankSystem::loadFromFile` | `FileIOException` (`std::runtime_error`) | Вывод сообщения, текущие счета в памяти остаются нетронутыми |
| 2 | Ошибка структуры файла, значений или дубликат номера | `BankSystem::loadFromFile`, `loadFromFile()` счетов | `DataFormatException` (`std::runtime_error`) | Вывод детализации, временный вектор не применяется к коллекции |
| 3 | Ошибка открытия или записи при сохранении | `BankSystem::saveToFile` | `FileIOException`, `std::runtime_error` | Перехват в `main`, вывод ошибки и запрос другого имени файла |
| 4 | Нечисловой ввод, пустая строка, пробелы в номере или дубликат счета | `readInt`, `readDouble`, `readNonEmptyLine`, `BankSystem::addAccount` | `std::invalid_argument` | Сообщение и повторный запрос ввода (или возврат в меню при дубликате) |
| 5 | Число вне диапазона (ставка, баланс, лимит, пункт меню) | `readInt`, `readDouble`, сеттеры счетов | `std::out_of_range` | Сообщение с границами и повторный запрос ввода |
| 6 | Снятие ниже неснижаемого остатка или сверх кредитного лимита | `BankAccount::withdraw`, `SavingsAccount::withdraw`, `CreditAccount::withdraw`, `CheckingAccount::chargeMonthlyFee` | `InsufficientFundsException` (`std::runtime_error`) | Вывод доступного лимита, баланс счета не меняется |
| 7 | Удаление по неверному индексу или отсутствующему номеру | `BankSystem::removeByIndex`, `removeByNumber`, `depositToAccount`, `withdrawFromAccount` | `std::out_of_range` | Сообщение пользователю и возврат в меню |
| 8 | Сортировка, поиск, вывод или операции над пустой базой | `BankSystem::ensureNotEmpty` | `std::logic_error` | Сообщение о пустой базе счетов и возврат в меню |

---

## Ответы на контрольные вопросы

### 1. Что такое сериализация? Для чего она нужна?
Сериализация переводит внутреннее состояние объекта в последовательность символов или байтов, чтобы сохранить данные в файл на диске, передать их по сети или обменяться ими с другой программой. При обратном процессе (десериализации) объекты восстанавливаются в памяти с сохранением их типов и значений полей.

### 2. Какие способы сериализации в C++ вы знаете?
Основные варианты: текстовая сериализация (построчный формат, CSV, JSON, XML), бинарная сериализация (запись и чтение необработанных байтов через `write`/`read`) и подключение специализированных библиотек вроде `Boost.Serialization`, `Protocol Buffers` или `nlohmann/json`.

### 3. В чём преимущества и недостатки текстовой сериализации?
Текстовые файлы легко читать и проверять в обычном редакторе, они не зависят от разрядности процессора, выравнивания полей в структурах и порядка байтов. К минусам относятся больший объем файла, время на преобразование чисел в текст и обратно, а также необходимость аккуратно обрабатывать переводы строк (например, `
` на Windows).

### 4. В чём преимущества и недостатки бинарной сериализации?
Бинарная сериализация работает быстрее и занимает меньше места на диске, так как числа не переводятся в символы. Главный минус: содержимое нельзя прочитать глазами, а прямой дамп через `sizeof(*this)` не работает для классов с `std::string`, `std::vector` или виртуальными таблицами (`vptr`), к тому же формат привязан к конкретному компилятору и архитектуре.

### 5. Что такое исключение? Для чего нужен механизм исключений?
Исключение представляет собой объект ошибки, который выбрасывается при возникновении нештатной ситуации во время выполнения программы. Механизм исключений позволяет не смешивать основной код с бесконечными проверками кодов возврата, передавать ошибку вверх по стеку вызовов до нужного обработчика и автоматически освобождать локальные ресурсы при раскрутке стека.

### 6. Какие конструкции используются для работы с исключениями (try, catch, throw)?
Блок `try { ... }` охватывает участок кода, где возможен сбой. Оператор `throw expr;` прерывает текущее выполнение и запускает поиск обработчика вверх по стеку. Блок `catch (const Type& e) { ... }` перехватывает исключение указанного или производного типа и выполняет восстановление.

### 7. В чём разница между catch (const std::exception& e) и catch (...)?
Обработчик `catch (const std::exception& e)` ловит только стандартные исключения и их наследников (включая `BankException`), позволяя получить текст ошибки через `e.what()`. Конструкция `catch (...)` перехватывает вообще любое выброшенное значение (хоть `int` или строку), но не дает доступа ни к типу, ни к описанию ошибки.

### 8. Какие стандартные классы исключений вы знаете?
Базовый `std::exception`, группа логических ошибок `std::logic_error` (`std::invalid_argument`, `std::out_of_range`, `std::domain_error`, `std::length_error`), группа ошибок выполнения `std::runtime_error` (`std::overflow_error`, `std::underflow_error`, `std::range_error`), а также `std::bad_alloc` и `std::bad_cast`.

### 9. Как создать собственный класс исключения?
Нужно унаследоваться от подходящего стандартного класса (обычно от `std::runtime_error` или `std::exception`) и передать сообщение в конструктор базового класса. В этом проекте так построены `BankException : public std::runtime_error` и его потомки `FileIOException`, `DataFormatException`, `InsufficientFundsException`.

### 10. Почему деструкторы не должны выбрасывать исключения?
В современном C++ деструкторы по умолчанию считаются `noexcept`. Если исключение вылетит из деструктора в момент раскрутки стека из-за другого активного исключения, стандарт языка требует немедленного аварийного завершения программы через `std::terminate()`.

### 11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?
В функциях `readInt` и `readDouble` строка сначала читается целиком через `std::getline`, затем разбирается через `std::stoi`/`std::stod` с проверкой непрочитанного хвоста и допустимого интервала. При неверном формате бросается `std::invalid_argument`, при выходе за границы `std::out_of_range`, а цикл `while (true)` перехватывает их и повторяет запрос.

### 12. Как обрабатывать ошибки при работе с файлами с помощью исключений?
После создания потока `std::ifstream`/`std::ofstream` проверяется `is_open()` (при сбое бросается `FileIOException`), во время чтения контролируется структура записей и допустимость полей (при нарушении бросается `DataFormatException`), а в конце записи проверяется состояние потока `if (!out)`.

### 13. Что такое RAII? Как он связан с исключениями?
RAII (Resource Acquisition Is Initialization) связывает владение ресурсом (динамической памятью, файловым дескриптором) с временем жизни локального объекта: захват происходит в конструкторе, а освобождение в деструкторе. Когда выбрасывается исключение и стек раскручивается, деструкторы `std::unique_ptr`, `std::vector` и файловых потоков вызываются автоматически, поэтому утечек не возникает.

### 14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?
Критичный участок создания крупных буферов или объектов через `new` оборачивают в `try { ... } catch (const std::bad_alloc& e) { ... }`. В обработчике можно освободить вспомогательные кэши, записать предупреждение и безопасно продолжить работу или завершить задачу.

### 15. В каких ситуациях в вашем проекте используются исключения?
Исключения задействованы во всех ключевых точках: ошибка открытия файла при чтении или записи (`FileIOException`), некорректный формат или дубликат счета в файле (`DataFormatException`), превышение доступного остатка или кредитного лимита (`InsufficientFundsException`), ошибки консольного ввода и дублирующиеся номера (`std::invalid_argument`), выход индекса или параметров счета за границы (`std::out_of_range`), а также вызов операций на пустой базе счетов (`std::logic_error`).

---

## Выводы

Разработана консольная система управления банковскими счетами (вариант 6) с использованием полиморфной иерархии классов (`BankAccount`, `SavingsAccount`, `CheckingAccount`, `CreditAccount`), умных указателей (`std::unique_ptr`), контейнеров и алгоритмов STL (`std::vector`, `std::map`, `std::set`, `std::sort`, `std::find_if`), текстовой сериализации в файл с защитой коллекции при ошибке разбора и обработки исключений на всех уровнях взаимодействия с пользователем, коллекцией и файловой системой.
