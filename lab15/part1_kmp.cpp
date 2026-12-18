#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;
using namespace chrono;

// Вычисление префикс-функции (pi[i] - длина наибольшего собственного префикса = суффикса), O(m)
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

// Алгоритм КМП: поиск с перекрытием (вариант 6), O(n + m)
// При совпадении j == m продолжаем с j = pi[j - 1], чтобы находить перекрывающиеся вхождения
vector<int> kmpSearchOverlapping(const string& text, const string& pattern, long long* comparisons = nullptr) {
    vector<int> positions;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    long long comps = 0;

    if (m == 0 || m > n) {
        if (comparisons) *comparisons = 0;
        return positions;
    }

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0;

    for (int i = 0; i < n; ++i) {
        while (j > 0) {
            ++comps;
            if (text[i] == pattern[j]) break;
            j = pi[j - 1];
        }
        ++comps;
        if (text[i] == pattern[j]) {
            ++j;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }

    if (comparisons) *comparisons = comps;
    return positions;
}

// Вариант КМП без перекрытия (для наглядного сравнения): сбрасываем j = 0 после совпадения
vector<int> kmpSearchNonOverlapping(const string& text, const string& pattern) {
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
            j = 0;
        }
    }
    return positions;
}

// Наивный алгоритм поиска всех вхождений, O(n * m)
vector<int> naiveSearch(const string& text, const string& pattern, long long* comparisons = nullptr) {
    vector<int> positions;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    long long comps = 0;

    if (m == 0 || m > n) {
        if (comparisons) *comparisons = 0;
        return positions;
    }

    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
            ++comps;
            if (text[i + j] != pattern[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            positions.push_back(i);
        }
    }

    if (comparisons) *comparisons = comps;
    return positions;
}

void printVector(const vector<int>& vec) {
    cout << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << vec[i];
    }
    cout << "]";
}

string generateRandomString(int length, int alphabetSize, mt19937& gen) {
    string s;
    s.reserve(static_cast<size_t>(length));
    uniform_int_distribution<int> dist(0, alphabetSize - 1);
    for (int i = 0; i < length; ++i) {
        s.push_back(static_cast<char>('a' + dist(gen)));
    }
    return s;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "=== 1. Вычисление префикс-функции ===" << endl;
    for (const string& s : {string("ababaca"), string("ababa"), string("aaaa"), string("abcabdabc")}) {
        cout << "Строка: \"" << s << "\" -> pi = ";
        printVector(computePrefixFunction(s));
        cout << endl;
    }

    cout << "\n=== 2. Сравнение поиска с перекрытием и без перекрытия ===" << endl;
    vector<pair<string, string>> demoCases = {
        {"ababaababcabab", "abab"},
        {"aaaaa", "aaa"},
        {"ababababa", "aba"},
        {"mississippi", "issi"}
    };

    for (const auto& [text, pattern] : demoCases) {
        vector<int> overlapPos = kmpSearchOverlapping(text, pattern);
        vector<int> nonOverlapPos = kmpSearchNonOverlapping(text, pattern);

        cout << "Текст: \"" << text << "\" | Образец: \"" << pattern << "\"" << endl;
        cout << "  С перекрытием:    ";
        printVector(overlapPos);
        cout << " (всего: " << overlapPos.size() << ")" << endl;
        cout << "  Без перекрытия:   ";
        printVector(nonOverlapPos);
        cout << " (всего: " << nonOverlapPos.size() << ")" << endl;
        cout << "  Визуализация вхождений с перекрытием:" << endl;
        cout << "    " << text << endl;
        for (int pos : overlapPos) {
            cout << "    " << string(static_cast<size_t>(pos), ' ') << pattern << " (pos=" << pos << ")" << endl;
        }
    }

    cout << "\n=== 3. Граничные случаи ===" << endl;
    vector<pair<string, string>> edgeCases = {
        {"abcdef", ""},
        {"abc", "abcdef"},
        {"abcdef", "xyz"},
        {"exact", "exact"},
        {"banana", "a"}
    };
    for (const auto& [text, pattern] : edgeCases) {
        vector<int> pos = kmpSearchOverlapping(text, pattern);
        cout << "text=\"" << text << "\", pattern=\"" << pattern << "\" -> ";
        printVector(pos);
        cout << endl;
    }

    cout << "\n=== 4. Сравнение производительности: случайный текст (алфавит {a, b}, образец \"ababbaba\") ===" << endl;
    cout << left << setw(12) << "Длина"
         << " | " << setw(18) << "Наивный (мкс)"
         << " | " << setw(14) << "КМП (мкс)"
         << " | " << setw(18) << "Сравн. наив."
         << " | " << setw(16) << "Сравн. КМП"
         << " | " << "Совпадение" << endl;

    mt19937 gen(42);
    string randPattern = "ababbaba";
    for (int n : {1000, 5000, 10000, 50000, 100000}) {
        string text = generateRandomString(n, 2, gen);
        long long naiveComps = 0, kmpComps = 0;

        auto t1 = high_resolution_clock::now();
        vector<int> naiveRes = naiveSearch(text, randPattern, &naiveComps);
        auto t2 = high_resolution_clock::now();
        auto naiveUs = duration_cast<microseconds>(t2 - t1).count();

        auto t3 = high_resolution_clock::now();
        vector<int> kmpRes = kmpSearchOverlapping(text, randPattern, &kmpComps);
        auto t4 = high_resolution_clock::now();
        auto kmpUs = duration_cast<microseconds>(t4 - t3).count();

        cout << left << setw(7) << n
             << " | " << setw(13) << naiveUs
             << " | " << setw(9) << kmpUs
             << " | " << setw(12) << naiveComps
             << " | " << setw(10) << kmpComps
             << " | " << (naiveRes == kmpRes ? "OK (" + to_string(kmpRes.size()) + ")" : "MISMATCH") << endl;
    }

    cout << "\n=== 5. Сравнение производительности: вырожденный случай \"aaa...a\" ===" << endl;
    cout << "--- 5a. Образец \"aaa...ab\" (длина 200, худший случай без вхождений) ---" << endl;
    cout << left << setw(12) << "Длина"
         << " | " << setw(18) << "Наивный (мкс)"
         << " | " << setw(14) << "КМП (мкс)"
         << " | " << setw(18) << "Сравн. наив."
         << " | " << setw(16) << "Сравн. КМП"
         << " | " << "Ускорение" << endl;

    string worstPattern = string(199, 'a') + 'b';
    for (int n : {5000, 10000, 20000, 40000}) {
        string text(static_cast<size_t>(n), 'a');
        long long naiveComps = 0, kmpComps = 0;

        auto t1 = high_resolution_clock::now();
        vector<int> naiveRes = naiveSearch(text, worstPattern, &naiveComps);
        auto t2 = high_resolution_clock::now();
        auto naiveUs = duration_cast<microseconds>(t2 - t1).count();

        auto t3 = high_resolution_clock::now();
        vector<int> kmpRes = kmpSearchOverlapping(text, worstPattern, &kmpComps);
        auto t4 = high_resolution_clock::now();
        auto kmpUs = duration_cast<microseconds>(t4 - t3).count();

        double ratio = kmpUs > 0 ? static_cast<double>(naiveUs) / kmpUs : 0.0;
        cout << left << setw(7) << n
             << " | " << setw(13) << naiveUs
             << " | " << setw(9) << kmpUs
             << " | " << setw(12) << naiveComps
             << " | " << setw(10) << kmpComps
             << " | " << fixed << setprecision(2) << ratio << "x"
             << (naiveRes == kmpRes ? "" : " [MISMATCH]") << endl;
    }

    cout << "\n--- 5b. Образец \"aaa...a\" (длина 100, максимум перекрывающихся вхождений) ---" << endl;
    cout << left << setw(12) << "Длина"
         << " | " << setw(18) << "Наивный (мкс)"
         << " | " << setw(14) << "КМП (мкс)"
         << " | " << setw(18) << "Сравн. наив."
         << " | " << setw(16) << "Сравн. КМП"
         << " | " << "Вхождений" << endl;

    string overlapPattern(100, 'a');
    for (int n : {5000, 10000, 20000, 40000}) {
        string text(static_cast<size_t>(n), 'a');
        long long naiveComps = 0, kmpComps = 0;

        auto t1 = high_resolution_clock::now();
        vector<int> naiveRes = naiveSearch(text, overlapPattern, &naiveComps);
        auto t2 = high_resolution_clock::now();
        auto naiveUs = duration_cast<microseconds>(t2 - t1).count();

        auto t3 = high_resolution_clock::now();
        vector<int> kmpRes = kmpSearchOverlapping(text, overlapPattern, &kmpComps);
        auto t4 = high_resolution_clock::now();
        auto kmpUs = duration_cast<microseconds>(t4 - t3).count();

        cout << left << setw(7) << n
             << " | " << setw(13) << naiveUs
             << " | " << setw(9) << kmpUs
             << " | " << setw(12) << naiveComps
             << " | " << setw(10) << kmpComps
             << " | " << (naiveRes == kmpRes ? to_string(kmpRes.size()) : "MISMATCH") << endl;
    }

    return 0;
}
