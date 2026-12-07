#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <fcntl.h>
#include <io.h>

using namespace std;
using namespace chrono;

// ================= ЧАСТЬ 1: РЮКЗАК 1D + ВОССТАНОВЛЕНИЕ =================

struct KnapsackResult {
    int maxValue;
    vector<int> selectedItems;
    int totalWeight;
};

KnapsackResult knapsack1DWithRecovery(int W, const vector<int>& weights, const vector<int>& values) {
    int n = (int)weights.size();
    vector<int> dp(W + 1, 0);
    vector<vector<bool>> chosen(W + 1, vector<bool>(n, false));

    for (int i = 0; i < n; ++i) {
        for (int w = W; w >= weights[i]; --w) {
            int candidate = dp[w - weights[i]] + values[i];
            if (candidate > dp[w]) {
                dp[w] = candidate;
                chosen[w] = chosen[w - weights[i]];
                chosen[w][i] = true;
            }
        }
    }

    vector<int> selected;
    int totalWeight = 0;
    for (int i = 0; i < n; ++i) {
        if (chosen[W][i]) {
            selected.push_back(i);
            totalWeight += weights[i];
        }
    }
    return { dp[W], selected, totalWeight };
}

// ================= ЧАСТЬ 2: LCS =================

int lcsRecursive(const string& X, const string& Y, int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (X[i - 1] == Y[j - 1]) {
        return 1 + lcsRecursive(X, Y, i - 1, j - 1);
    }
    return max(lcsRecursive(X, Y, i - 1, j), lcsRecursive(X, Y, i, j - 1));
}

int lcsMemo(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo) {
    if (i == 0 || j == 0) return 0;
    if (memo[i][j] != -1) return memo[i][j];
    if (X[i - 1] == Y[j - 1]) {
        memo[i][j] = 1 + lcsMemo(X, Y, i - 1, j - 1, memo);
    }
    else {
        memo[i][j] = max(lcsMemo(X, Y, i - 1, j, memo), lcsMemo(X, Y, i, j - 1, memo));
    }
    return memo[i][j];
}

int lcsTable(const string& X, const string& Y) {
    int m = (int)X.size();
    int n = (int)Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[m][n];
}

// ================= ГЛАВНАЯ ФУНКЦИЯ =================

int main() {
    // Включаем поддержку Юникода (UTF-16) прямо в консоли Windows
    _setmode(_fileno(stdout), _O_U16TEXT);

    wcout << L"=== Вариант 6. Часть 1: рюкзак 1D + восстановление ===\n";

    vector<int> weights = { 2, 3, 4, 5 };
    vector<int> values = { 3, 4, 5, 8 };
    int W = 10;

    KnapsackResult res = knapsack1DWithRecovery(W, weights, values);

    wcout << L"Максимальная стоимость: " << res.maxValue << L"\n";
    wcout << L"Выбранные предметы (индексы): ";
    for (int idx : res.selectedItems) {
        wcout << idx << L" ";
    }
    wcout << L"\n";
    wcout << L"Вес выбранных предметов: " << res.totalWeight << L" (из " << W << L")\n";

    wcout << L"Детали выбора:\n";
    for (int idx : res.selectedItems) {
        wcout << L"  предмет " << idx << L": вес = " << weights[idx] << L", стоимость = " << values[idx] << L"\n";
    }

    wcout << L"\n=== Вариант 6. Часть 2: LCS через рекурсию + мемоизацию ===\n";

    string X = "ABCBDAB";
    string Y = "BDCABA";
    int m = (int)X.size();
    int n = (int)Y.size();

    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
    int lcsLen = lcsMemo(X, Y, m, n, memo);

    wcout << L"X: " << X.c_str() << L"\n";
    wcout << L"Y: " << Y.c_str() << L"\n";
    wcout << L"Длина LCS: " << lcsLen << L"\n";

    wcout << L"\n=== Вариант 6. Часть 3: сравнение подходов LCS ===\n";

    auto start = high_resolution_clock::now();
    int lenRec = lcsRecursive(X, Y, m, n);
    auto end = high_resolution_clock::now();
    auto timeRec = duration_cast<microseconds>(end - start).count();

    vector<vector<int>> memo2(m + 1, vector<int>(n + 1, -1));

    start = high_resolution_clock::now();
    int lenMemo = lcsMemo(X, Y, m, n, memo2);
    end = high_resolution_clock::now();
    auto timeMemo = duration_cast<microseconds>(end - start).count();

    start = high_resolution_clock::now();
    int lenTable = lcsTable(X, Y);
    end = high_resolution_clock::now();
    auto timeTable = duration_cast<microseconds>(end - start).count();

    wcout << L"X: " << X.c_str() << L" (длина " << m << L")\n";
    wcout << L"Y: " << Y.c_str() << L" (длина " << n << L")\n";
    wcout << L"Рекурсивный:      длина = " << lenRec << L", время = " << timeRec << L" мкс\n";
    wcout << L"С мемоизацией:    длина = " << lenMemo << L", время = " << timeMemo << L" мкс\n";
    wcout << L"Табличный:        длина = " << lenTable << L", время = " << timeTable << L" мкс\n";

    return 0;
}