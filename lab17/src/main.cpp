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
