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
