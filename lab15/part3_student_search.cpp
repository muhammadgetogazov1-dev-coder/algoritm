#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include <windows.h>

using namespace std;

vector<int> computePrefixFunction(const string& pattern) {
    int m = static_cast<int>(pattern.size());
    vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            ++j;
        }
        pi[i] = j;
    }
    return pi;
}

// КМП-поиск с перекрытием (вариант 6)
vector<int> kmpSearchOverlapping(const string& text, const string& pattern) {
    vector<int> positions;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    if (m == 0 || m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            ++j;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

string trimSpaces(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

// Разбор строк формата "Имя: балл" для обработки по варианту 6
vector<pair<string, double>> parseStudents(const string& text) {
    vector<pair<string, double>> students;
    istringstream iss(text);
    string line;
    while (getline(iss, line)) {
        size_t colon = line.find(':');
        if (colon == string::npos) continue;

        string name = trimSpaces(line.substr(0, colon));
        string scoreStr = trimSpaces(line.substr(colon + 1));
        for (char& ch : scoreStr) {
            if (ch == ',') ch = '.';
        }
        if (name.empty() || scoreStr.empty()) continue;

        try {
            size_t pos = 0;
            double score = stod(scoreStr, &pos);
            if (pos == scoreStr.size()) {
                students.emplace_back(name, score);
            }
        } catch (const exception&) {
            // Строка не содержит числового балла - пропускаем
        }
    }
    return students;
}

// Подсчет номера строки (1-based) для каждой найденной позиции в тексте
vector<int> computeLineNumbers(const string& text, const vector<int>& positions) {
    vector<int> lines;
    lines.reserve(positions.size());
    for (int pos : positions) {
        int lineNum = 1 + static_cast<int>(count(text.begin(), text.begin() + pos, '\n'));
        lines.push_back(lineNum);
    }
    return lines;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "=== Анализатор текста: КМП (с перекрытием) + STL (вариант 6) ===" << endl;
    cout << "Выберите источник текста:\n"
         << "  1. Ввести текст с клавиатуры\n"
         << "  2. Прочитать текст из файла\n"
         << "Выбор: ";

    string modeStr;
    if (!getline(cin, modeStr)) return 0;
    int mode = 2;
    try {
        mode = stoi(trimSpaces(modeStr));
    } catch (const exception&) {
        mode = 2;
    }

    string text;
    if (mode == 1) {
        cout << "Введите строки текста (пустая строка END для завершения):" << endl;
        string line;
        while (getline(cin, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line == "END") break;
            if (!text.empty()) text += '\n';
            text += line;
        }
    } else {
        cout << "Введите путь к файлу (Enter для data/students.txt): ";
        string path;
        getline(cin, path);
        path = trimSpaces(path);
        if (path.empty()) path = "data/students.txt";

        ifstream fin(path);
        if (!fin.is_open()) {
            cerr << "Ошибка: не удалось открыть файл \"" << path << "\"" << endl;
            return 1;
        }
        ostringstream buf;
        buf << fin.rdbuf();
        text = buf.str();
        cout << "Прочитано символов: " << text.size() << " из " << path << endl;
    }

    cout << "Введите образец для поиска: ";
    string pattern;
    getline(cin, pattern);
    if (!pattern.empty() && pattern.back() == '\r') pattern.pop_back();

    if (pattern.empty()) {
        cerr << "Ошибка: образец для поиска не может быть пустым." << endl;
        return 1;
    }

    // 1. Поиск КМП с перекрытием
    vector<int> pi = computePrefixFunction(pattern);
    vector<int> positions = kmpSearchOverlapping(text, pattern);
    vector<int> lineNums = computeLineNumbers(text, positions);

    cout << "\n--- Результаты КМП-поиска (с перекрытием) ---" << endl;
    cout << "Префикс-функция образца: [";
    for (size_t i = 0; i < pi.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << pi[i];
    }
    cout << "]" << endl;
    cout << "Найдено вхождений: " << positions.size() << endl;
    if (!positions.empty()) {
        cout << "Позиции (и номера строк): ";
        for (size_t i = 0; i < positions.size(); ++i) {
            if (i > 0) cout << ", ";
            cout << positions[i] << " (стр. " << lineNums[i] << ")";
        }
        cout << endl;
    }

    // 2. Дополнительная обработка через STL по варианту 6 (сортировка студентов по баллам)
    cout << "\n--- Дополнительная обработка STL (вариант 6) ---" << endl;
    vector<pair<string, double>> students = parseStudents(text);

    if (!students.empty()) {
        sort(students.begin(), students.end(),
            [](const pair<string, double>& a, const pair<string, double>& b) {
                if (a.second != b.second) return a.second > b.second;
                return a.first < b.first;
            });

        cout << "Рейтинг студентов по убыванию баллов (" << students.size() << "):" << endl;
        cout << fixed << setprecision(1);
        for (size_t i = 0; i < students.size(); ++i) {
            cout << "  " << (i + 1) << ". " << setw(24) << left << students[i].first
                 << right << setw(5) << students[i].second << " б." << endl;
        }

        double total = accumulate(students.begin(), students.end(), 0.0,
            [](double acc, const pair<string, double>& s) { return acc + s.second; });
        double avg = total / static_cast<double>(students.size());
        auto [minIt, maxIt] = minmax_element(students.begin(), students.end(),
            [](const pair<string, double>& a, const pair<string, double>& b) {
                return a.second < b.second;
            });
        int honors = static_cast<int>(count_if(students.begin(), students.end(),
            [](const pair<string, double>& s) { return s.second >= 85.0; }));

        cout << fixed << setprecision(2);
        cout << "Средний балл: " << avg
             << " | Минимум: " << minIt->second << " (" << minIt->first << ")"
             << " | Максимум: " << maxIt->second << " (" << maxIt->first << ")"
             << " | Отличников (>= 85): " << honors << endl;
    } else {
        // Если текст не содержит записей вида "Имя: балл", сортируем уникальные токены по длине
        set<string> uniqTokens;
        istringstream iss(text);
        string tok;
        while (iss >> tok) {
            uniqTokens.insert(tok);
        }
        vector<pair<string, size_t>> tokensByLen;
        tokensByLen.reserve(uniqTokens.size());
        for (const string& w : uniqTokens) {
            tokensByLen.emplace_back(w, w.size());
        }
        sort(tokensByLen.begin(), tokensByLen.end(),
            [](const pair<string, size_t>& a, const pair<string, size_t>& b) {
                if (a.second != b.second) return a.second > b.second;
                return a.first < b.first;
            });
        cout << "Записи вида \"Студент: балл\" не найдены; сортировка уникальных слов по длине ("
             << tokensByLen.size() << "):" << endl;
        for (size_t i = 0; i < tokensByLen.size() && i < 10; ++i) {
            cout << "  " << (i + 1) << ". " << tokensByLen[i].first
                 << " (байт: " << tokensByLen[i].second << ")" << endl;
        }
    }

    return 0;
}
