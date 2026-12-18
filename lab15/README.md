# Лабораторная работа №15: Алгоритм Кнута-Морриса-Пратта. STL (обзор)

Дисциплина: Алгоритмы и структуры данных (семестр 3)  
Студент: Гетогазов Мухаммад Умарович  
Группа: ПИЖ-б-о-25-2(1)  
Вариант: 6  
Язык и компилятор: C++17, MinGW `g++`  

---

## Содержание
1. [Цель работы](#цель-работы)
2. [Теоретическая часть](#теоретическая-часть)
3. [Постановка задачи](#постановка-задачи)
4. [Структура папки и сборка](#структура-папки-и-сборка)
5. [Листинги программ](#листинги-программ)
6. [Результаты работы](#результаты-работы)
7. [Анализ сложности алгоритма КМП](#анализ-сложности-алгоритма-кмп)
8. [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)
9. [Выводы](#выводы)

---

## Цель работы

Изучить и реализовать вычисление префикс-функции и алгоритм поиска подстроки Кнута-Морриса-Пратта (КМП) с поддержкой перекрывающихся вхождений; сравнить скорость и число сравнений КМП и наивного поиска на случайных и вырожденных входных данных; освоить контейнеры, итераторы и алгоритмы стандартной библиотеки шаблонов (STL) и применить `vector`, `sort`, `pair` для сортировки списка студентов по баллам.

---

## Теоретическая часть

Задача поиска подстроки (pattern matching): даны текст `T` длины `n` и образец `P` длины `m`, требуется найти все индексы начала `P` в `T`.

- **Наивный поиск** последовательно проверяет совпадение образца со сдвигом `0 .. n - m`. При частых частичных совпадениях указатель в тексте постоянно откатывается назад, что дает сложность `O(n * m)` при `O(1)` дополнительной памяти.
- **Префикс-функция `pi[i]`** для строки `P` равна длине наибольшего собственного префикса подстроки `P[0..i]`, который также является ее суффиксом. Массив `pi` строится за `O(m)` времени и занимает `O(m)` памяти.
- **Алгоритм КМП** использует вычисленный массив `pi`: при несовпадении на позиции `j` образец сдвигается за счет перехода `j = pi[j - 1]` без возврата индекса `i` в тексте. Чтобы находить **перекрывающиеся вхождения** (вариант 6), после полного совпадения `j == m` выполняется такой же откат `j = pi[j - 1]` вместо сброса `j = 0`.

| Алгоритм | Временная сложность | Дополнительная память | Поведение при несовпадении |
| :--- | :--- | :--- | :--- |
| Наивный | `O(n * m)` | `O(1)` | Возврат по тексту и сдвиг на 1 символ |
| КМП | `O(n + m)` | `O(m)` | Откат только по образцу (`j = pi[j - 1]`), `i` идет вперед |

Основные группы контейнеров STL:

| Категория | Контейнеры | Базовая структура | Сложность основных операций |
| :--- | :--- | :--- | :--- |
| Последовательные | `vector`, `list`, `deque`, `array` | Непрерывный массив, двусвязный список, блочный буфер | `O(1)` доступ по индексу у `vector`/`deque`; `O(1)` вставка в любой узел у `list` |
| Ассоциативные | `set`, `map`, `multiset`, `multimap` | Красно-черное дерево | `O(log n)` поиск, вставка, удаление; порядок по ключу |
| Неупорядоченные | `unordered_set`, `unordered_map` | Хеш-таблица | `O(1)` в среднем, `O(n)` в худшем; без сортировки |
| Адаптеры | `stack`, `queue`, `priority_queue` | Обертка над другим контейнером | Ограниченный интерфейс (LIFO, FIFO, куча) |

---

## Постановка задачи

Вариант 6:

1. **Часть 1. Алгоритм КМП (`part1_kmp.cpp`):** реализовать вычисление префикс-функции и поиск подстроки алгоритмом КМП **с перекрытием** (`j = pi[j - 1]` при совпадении), показать разницу с поиском без перекрытия и визуализировать позиции вхождений, проверить граничные случаи и сравнить КМП с наивным поиском по времени и числу сравнений.
2. **Часть 2. STL (`part2_stl.cpp`):** решить задачу **сортировки студентов по баллам** с использованием `vector`, `sort` и `pair` (сортировка по убыванию/возрастанию баллов и по фамилии, вычисление среднего, минимума/максимума, отбор отличников через `copy_if` и удаление оценок ниже `60.0` идиомой `erase-remove`), а также продемонстрировать `list`, `deque`, `set`, `map`, `unordered_set`, `unordered_map` и разные типы итераторов.
3. **Часть 3. Применение (`part3_student_search.cpp`):** реализовать программу, считывающую текст из файла (например, `data/students.txt`) или с клавиатуры, выполняющую поиск всех вхождений образца через КМП с перекрытием (с выводом позиций и номеров строк) и дополнительную обработку по варианту 6 через `vector<pair<string, double>>` и `sort`.

---

## Структура папки и сборка

```text
lab15/
├── data/
│   └── students.txt             # Исходный файл со списком студентов и баллов
├── part1_kmp.cpp                # Часть 1: префикс-функция, КМП с перекрытием, бенчмарк
├── part2_stl.cpp                # Часть 2: сортировка студентов (vector, sort, pair) и обзор STL
├── part3_student_search.cpp     # Часть 3: консольный анализатор текста (файл / клавиатура)
└── README.md                    # Отчет по лабораторной работе
```

Команды сборки и запуска в PowerShell (MinGW `g++`):

```powershell
g++ -Wall -Wextra -Werror -std=c++17 part1_kmp.cpp -o part1_kmp.exe
.\part1_kmp.exe

g++ -Wall -Wextra -Werror -std=c++17 part2_stl.cpp -o part2_stl.exe
.\part2_stl.exe

g++ -Wall -Wextra -Werror -std=c++17 part3_student_search.cpp -o part3_student_search.exe
.\part3_student_search.exe
```

Все три программы компилируются с флагами `-Wall -Wextra -Werror` без предупреждений.

---

## Листинги программ

### Часть 1. Алгоритм КМП с перекрытием (`part1_kmp.cpp`)

```cpp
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
```

### Часть 2. Обзор STL и сортировка студентов (`part2_stl.cpp`)

```cpp
#include <algorithm>
#include <deque>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <windows.h>

using namespace std;

using Student = pair<string, double>;

void printStudents(const string& title, const vector<Student>& students) {
    cout << "\n--- " << title << " (" << students.size() << ") ---" << endl;
    cout << fixed << setprecision(1);
    for (size_t i = 0; i < students.size(); ++i) {
        cout << setw(2) << (i + 1) << ". " << setw(24) << left << students[i].first
             << right << setw(5) << students[i].second << " б." << endl;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "=== 1. Вариант 6: сортировка студентов по баллам (vector, sort, pair) ===" << endl;

    vector<Student> students = {
        {"Иванов Алексей", 84.5},
        {"Петрова Марина", 95.0},
        {"Гетогазов Мухаммад", 92.5},
        {"Соколов Денис", 61.0},
        {"Морозова Елена", 95.0},
        {"Кузнецов Артем", 48.0},
        {"Волкова Дарья", 88.0},
        {"Новиков Илья", 76.5},
        {"Орлова Анна", 52.0},
        {"Лебедев Роман", 92.5}
    };

    printStudents("Исходный список", students);

    // Сортировка по убыванию баллов, при равенстве баллов - по алфавиту
    vector<Student> byScoreDesc = students;
    sort(byScoreDesc.begin(), byScoreDesc.end(), [](const Student& a, const Student& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    printStudents("По убыванию баллов", byScoreDesc);

    // Сортировка по возрастанию баллов
    vector<Student> byScoreAsc = students;
    sort(byScoreAsc.begin(), byScoreAsc.end(), [](const Student& a, const Student& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });
    printStudents("По возрастанию баллов", byScoreAsc);

    // Сортировка по алфавиту (std::pair сравнивается лексикографически по first, затем по second)
    vector<Student> byName = students;
    sort(byName.begin(), byName.end());
    printStudents("По алфавиту", byName);

    // Статистика с помощью алгоритмов <algorithm> и <numeric>
    double sum = accumulate(students.begin(), students.end(), 0.0,
        [](double acc, const Student& s) { return acc + s.second; });
    double avg = sum / static_cast<double>(students.size());

    auto [minIt, maxIt] = minmax_element(students.begin(), students.end(),
        [](const Student& a, const Student& b) { return a.second < b.second; });

    int excellentCount = static_cast<int>(count_if(students.begin(), students.end(),
        [](const Student& s) { return s.second >= 85.0; }));

    cout << "\n--- Статистика группы ---" << endl;
    cout << fixed << setprecision(2);
    cout << "Средний балл: " << avg << endl;
    cout << "Минимум: " << minIt->first << " (" << minIt->second << ")" << endl;
    cout << "Максимум: " << maxIt->first << " (" << maxIt->second << ")" << endl;
    cout << "Отличников (>= 85.0): " << excellentCount << endl;

    // Отбор отличников через copy_if
    vector<Student> excellent;
    copy_if(byScoreDesc.begin(), byScoreDesc.end(), back_inserter(excellent),
        [](const Student& s) { return s.second >= 85.0; });
    printStudents("Отличники (copy_if)", excellent);

    // Удаление неуспевающих (< 60.0) через идиому erase-remove
    vector<Student> passed = byScoreDesc;
    passed.erase(remove_if(passed.begin(), passed.end(),
        [](const Student& s) { return s.second < 60.0; }),
        passed.end());
    printStudents("После удаления баллов < 60.0 (erase-remove)", passed);

    cout << "\n=== 2. Обзор контейнеров и итераторов STL ===" << endl;

    // list: двусвязный список с O(1) вставкой в начало и конец
    list<int> lst = {10, 20, 30, 40};
    lst.push_front(5);
    lst.push_back(50);
    cout << "list (обычный обход):     ";
    for (auto it = lst.cbegin(); it != lst.cend(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // deque: двусторонняя очередь
    deque<int> dq = {2, 3, 4};
    dq.push_front(1);
    dq.push_back(5);
    cout << "deque (обратный обход):   ";
    for (auto it = dq.rbegin(); it != dq.rend(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // set: упорядоченное множество уникальных целых баллов
    set<int> uniqueRounded;
    for (const auto& s : students) {
        uniqueRounded.insert(static_cast<int>(s.second));
    }
    cout << "set (уникальные баллы):   ";
    for (int val : uniqueRounded) {
        cout << val << " ";
    }
    cout << endl;

    // map: упорядоченный словарь распределения по категориям оценок
    map<string, int> gradeBuckets;
    for (const auto& s : students) {
        if (s.second >= 85.0) gradeBuckets["Отлично (85-100)"]++;
        else if (s.second >= 70.0) gradeBuckets["Хорошо (70-84)"]++;
        else if (s.second >= 60.0) gradeBuckets["Удовл. (60-69)"]++;
        else gradeBuckets["Неудовл. (<60)"]++;
    }
    cout << "map (категории оценок):" << endl;
    for (const auto& [label, cnt] : gradeBuckets) {
        cout << "  " << label << ": " << cnt << endl;
    }

    // unordered_set и unordered_map: хеш-контейнеры со средним O(1) доступом
    unordered_set<string> honorNames;
    for (const auto& s : excellent) {
        honorNames.insert(s.first);
    }
    cout << "unordered_set (отличников): " << honorNames.size()
         << ", проверка \"Гетогазов Мухаммад\": "
         << (honorNames.count("Гетогазов Мухаммад") ? "да" : "нет") << endl;

    unordered_map<string, int> firstLetterFreq;
    for (const auto& s : students) {
        string key = s.first.substr(0, 2); // первый кириллический символ в UTF-8 (2 байта)
        firstLetterFreq[key]++;
    }
    cout << "unordered_map (уникальных начальных букв фамилий): " << firstLetterFreq.size() << endl;

    return 0;
}
```

### Часть 3. Применение КМП и STL (`part3_student_search.cpp`)

```cpp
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
```

### Тестовый файл (`data/students.txt`)

```text
Иванов Алексей: 84.5
Петрова Марина: 95.0
Гетогазов Мухаммад: 92.5
Соколов Денис: 61.0
Морозова Елена: 95.0
Кузнецов Артем: 54.0
Волкова Дарья: 88.0
Лебедев Роман: 79.5
```

---

## Результаты работы

### Вывод `part1_kmp.exe`

```text
=== 1. Вычисление префикс-функции ===
Строка: "ababaca" -> pi = [0, 0, 1, 2, 3, 0, 1]
Строка: "ababa" -> pi = [0, 0, 1, 2, 3]
Строка: "aaaa" -> pi = [0, 1, 2, 3]
Строка: "abcabdabc" -> pi = [0, 0, 0, 1, 2, 0, 1, 2, 3]

=== 2. Сравнение поиска с перекрытием и без перекрытия ===
Текст: "ababaababcabab" | Образец: "abab"
  С перекрытием:    [0, 5, 10] (всего: 3)
  Без перекрытия:   [0, 5, 10] (всего: 3)
  Визуализация вхождений с перекрытием:
    ababaababcabab
    abab (pos=0)
         abab (pos=5)
              abab (pos=10)
Текст: "aaaaa" | Образец: "aaa"
  С перекрытием:    [0, 1, 2] (всего: 3)
  Без перекрытия:   [0] (всего: 1)
  Визуализация вхождений с перекрытием:
    aaaaa
    aaa (pos=0)
     aaa (pos=1)
      aaa (pos=2)
Текст: "ababababa" | Образец: "aba"
  С перекрытием:    [0, 2, 4, 6] (всего: 4)
  Без перекрытия:   [0, 4] (всего: 2)
  Визуализация вхождений с перекрытием:
    ababababa
    aba (pos=0)
      aba (pos=2)
        aba (pos=4)
          aba (pos=6)
Текст: "mississippi" | Образец: "issi"
  С перекрытием:    [1, 4] (всего: 2)
  Без перекрытия:   [1] (всего: 1)
  Визуализация вхождений с перекрытием:
    mississippi
     issi (pos=1)
        issi (pos=4)

=== 3. Граничные случаи ===
text="abcdef", pattern="" -> []
text="abc", pattern="abcdef" -> []
text="abcdef", pattern="xyz" -> []
text="exact", pattern="exact" -> [0]
text="banana", pattern="a" -> [1, 3, 5]

=== 4. Сравнение производительности: случайный текст (алфавит {a, b}, образец "ababbaba") ===
Длина   | Наивный (мкс) | КМП (мкс) | Сравн. наив. | Сравн. КМП | Совпадение
1000    | 37            | 39        | 2010         | 1896       | OK (4)
5000    | 182           | 185       | 9945         | 9408       | OK (21)
10000   | 379           | 370       | 20015        | 18945      | OK (44)
50000   | 1813          | 1879      | 99614        | 94264      | OK (223)
100000  | 3671          | 3682      | 199188       | 188602     | OK (415)

=== 5. Сравнение производительности: вырожденный случай "aaa...a" ===
--- 5a. Образец "aaa...ab" (длина 200, худший случай без вхождений) ---
Длина   | Наивный (мкс) | КМП (мкс) | Сравн. наив. | Сравн. КМП | Ускорение
5000    | 14418         | 264       | 960200       | 14800      | 54.61x
10000   | 29035         | 472       | 1960200      | 29800      | 61.51x
20000   | 59268         | 982       | 3960200      | 59800      | 60.35x
40000   | 124076        | 1969      | 7960200      | 119800     | 63.01x

--- 5b. Образец "aaa...a" (длина 100, максимум перекрывающихся вхождений) ---
Длина   | Наивный (мкс) | КМП (мкс) | Сравн. наив. | Сравн. КМП | Вхождений
5000    | 7292          | 263       | 490100       | 9999       | 4901
10000   | 14617         | 512       | 990100       | 19999      | 9901
20000   | 30047         | 1026      | 1990100      | 39999      | 19901
40000   | 61700         | 3138      | 3990100      | 79999      | 39901
```

### Вывод `part2_stl.exe`

```text
=== 1. Вариант 6: сортировка студентов по баллам (vector, sort, pair) ===

--- Исходный список (10) ---
 1. Иванов Алексей 84.5 б.
 2. Петрова Марина 95.0 б.
 3. Гетогазов Мухаммад 92.5 б.
 4. Соколов Денис 61.0 б.
 5. Морозова Елена 95.0 б.
 6. Кузнецов Артем 48.0 б.
 7. Волкова Дарья 88.0 б.
 8. Новиков Илья  76.5 б.
 9. Орлова Анна    52.0 б.
10. Лебедев Роман 92.5 б.

--- По убыванию баллов (10) ---
 1. Морозова Елена 95.0 б.
 2. Петрова Марина 95.0 б.
 3. Гетогазов Мухаммад 92.5 б.
 4. Лебедев Роман 92.5 б.
 5. Волкова Дарья 88.0 б.
 6. Иванов Алексей 84.5 б.
 7. Новиков Илья  76.5 б.
 8. Соколов Денис 61.0 б.
 9. Орлова Анна    52.0 б.
10. Кузнецов Артем 48.0 б.

--- По возрастанию баллов (10) ---
 1. Кузнецов Артем 48.0 б.
 2. Орлова Анна    52.0 б.
 3. Соколов Денис 61.0 б.
 4. Новиков Илья  76.5 б.
 5. Иванов Алексей 84.5 б.
 6. Волкова Дарья 88.0 б.
 7. Гетогазов Мухаммад 92.5 б.
 8. Лебедев Роман 92.5 б.
 9. Морозова Елена 95.0 б.
10. Петрова Марина 95.0 б.

--- По алфавиту (10) ---
 1. Волкова Дарья 88.0 б.
 2. Гетогазов Мухаммад 92.5 б.
 3. Иванов Алексей 84.5 б.
 4. Кузнецов Артем 48.0 б.
 5. Лебедев Роман 92.5 б.
 6. Морозова Елена 95.0 б.
 7. Новиков Илья  76.5 б.
 8. Орлова Анна    52.0 б.
 9. Петрова Марина 95.0 б.
10. Соколов Денис 61.0 б.

--- Статистика группы ---
Средний балл: 78.50
Минимум: Кузнецов Артем (48.00)
Максимум: Морозова Елена (95.00)
Отличников (>= 85.0): 5

--- Отличники (copy_if) (5) ---
 1. Морозова Елена 95.0 б.
 2. Петрова Марина 95.0 б.
 3. Гетогазов Мухаммад 92.5 б.
 4. Лебедев Роман 92.5 б.
 5. Волкова Дарья 88.0 б.

--- После удаления баллов < 60.0 (erase-remove) (8) ---
 1. Морозова Елена 95.0 б.
 2. Петрова Марина 95.0 б.
 3. Гетогазов Мухаммад 92.5 б.
 4. Лебедев Роман 92.5 б.
 5. Волкова Дарья 88.0 б.
 6. Иванов Алексей 84.5 б.
 7. Новиков Илья  76.5 б.
 8. Соколов Денис 61.0 б.

=== 2. Обзор контейнеров и итераторов STL ===
list (обычный обход):     5 10 20 30 40 50 
deque (обратный обход):   5 4 3 2 1 
set (уникальные баллы):   48 52 61 76 84 88 92 95 
map (категории оценок):
  Неудовл. (<60): 2
  Отлично (85-100): 5
  Удовл. (60-69): 1
  Хорошо (70-84): 2
unordered_set (отличников): 5, проверка "Гетогазов Мухаммад": да
unordered_map (уникальных начальных букв фамилий): 10
```

### Вывод `part3_student_search.exe` (чтение из `data/students.txt`, образец `"ов"`)

```text
=== Анализатор текста: КМП (с перекрытием) + STL (вариант 6) ===
Выберите источник текста:
  1. Ввести текст с клавиатуры
  2. Прочитать текст из файла
Выбор: Введите путь к файлу (Enter для data/students.txt): Прочитано символов: 274 из data/students.txt
Введите образец для поиска: 
--- Результаты КМП-поиска (с перекрытием) ---
Префикс-функция образца: [0, 0, 1, 0]
Найдено вхождений: 7
Позиции (и номера строк): 8 (стр. 1), 42 (стр. 2), 82 (стр. 3), 120 (стр. 4), 152 (стр. 5), 188 (стр. 6), 218 (стр. 7)

--- Дополнительная обработка STL (вариант 6) ---
Рейтинг студентов по убыванию баллов (8):
  1. Морозова Елена 95.0 б.
  2. Петрова Марина 95.0 б.
  3. Гетогазов Мухаммад 92.5 б.
  4. Волкова Дарья 88.0 б.
  5. Иванов Алексей 84.5 б.
  6. Лебедев Роман 79.5 б.
  7. Соколов Денис 61.0 б.
  8. Кузнецов Артем 54.0 б.
Средний балл: 81.19 | Минимум: 54.00 (Кузнецов Артем) | Максимум: 95.00 (Петрова Марина) | Отличников (>= 85): 4
```

### Вывод `part3_student_search.exe` (ввод с клавиатуры, образец `"aba"`)

```text
=== Анализатор текста: КМП (с перекрытием) + STL (вариант 6) ===
Выберите источник текста:
  1. Ввести текст с клавиатуры
  2. Прочитать текст из файла
Выбор: Введите строки текста (пустая строка END для завершения):
Введите образец для поиска: 
--- Результаты КМП-поиска (с перекрытием) ---
Префикс-функция образца: [0, 0, 1]
Найдено вхождений: 4
Позиции (и номера строк): 64 (стр. 3), 66 (стр. 3), 69 (стр. 3), 71 (стр. 3)

--- Дополнительная обработка STL (вариант 6) ---
Рейтинг студентов по убыванию баллов (2):
  1. Абаева Лейла  96.5 б.
  2. Сидоров Кирилл 78.0 б.
Средний балл: 87.25 | Минимум: 78.00 (Сидоров Кирилл) | Максимум: 96.50 (Абаева Лейла) | Отличников (>= 85): 1
```

В последнем прогоне в строке `"ababaababa"` образец `"aba"` найден на позициях `64, 66, 69, 71`, то есть перекрывающиеся вхождения на индексах `64` и `66` (и `69` и `71`) корректно учтены.

---

## Анализ сложности алгоритма КМП

1. **Построение префикс-функции `computePrefixFunction(P)`:** цикл по `i` от `1` до `m - 1` делает на каждой итерации не более одного увеличения `j` (`++j`). Суммарное число откатов `j = pi[j - 1]` во внутреннем цикле `while` за весь проход не может превысить число увеличений `j`, поэтому общее время работы составляет `O(m)`, дополнительная память `O(m)`.
2. **Поиск подстроки `kmpSearchOverlapping(T, P)`:** аналогично индекс `i` по тексту проходит ровно от `0` до `n - 1` без возвратов, а значение `j` увеличивается не чаще одного раза на шаг и уменьшается не чаще `n` раз за весь поиск (в том числе при откате `j = pi[j - 1]` после нахождения очередного перекрывающегося вхождения). Общая сложность `O(n + m)`.
3. **Сопоставление с замерами:**
   - На случайном тексте из алфавита `{a, b}` при `n = 100000` оба алгоритма укладываются примерно в `3.7 мс` (`199188` сравнений у наивного против `188602` у КМП), так как несовпадения происходят в среднем через 1-2 символа.
   - На вырожденном тексте `"aaa...a"` длины `40000` и образце `"aaa...ab"` длины `200` наивный поиск делает `7 960 200` сравнений (`124 076 мкс`), а КМП делает `119 800` сравнений (`1 969 мкс`) и работает в **63.01 раза быстрее**.
   - На тексте `"aaa...a"` длины `40000` с образцом из 100 букв `'a'` найдены все `39 901` перекрывающееся вхождение; КМП тратит `79 999` сравнений (`3 138 мкс`) против `3 990 100` сравнений (`61 700 мкс`) у наивного алгоритма.

---

## Ответы на контрольные вопросы

### 1. В чём заключается идея алгоритма Кнута-Морриса-Пратта?
Основная идея в том, чтобы не начинать сравнение заново с позиции `i + 1` в тексте при несовпадении на `j`-м символе образца. Информация о уже совпавшей части образца `P[0..j-1]` позволяет сдвинуть образец сразу на такое смещение, при котором его префикс совпадает с уже прочитанным суффиксом текста, не возвращая указатель по тексту назад.

### 2. Что такое префикс-функция и как она вычисляется?
Префикс-функция `pi[i]` - это длина наибольшего собственного префикса строки `s[0..i]`, который одновременно является ее суффиксом (`pi[0] = 0`). При вычислении для позиции `i` сначала берется кандидат `j = pi[i - 1]`; пока `j > 0` и `s[i] != s[j]`, делается переход `j = pi[j - 1]`; затем при `s[i] == s[j]` счетчик `j` увеличивается на 1 и записывается в `pi[i]`.

### 3. Какова временная сложность алгоритма КМП? Почему?
Временная сложность равна `O(n + m)`, где `n` - длина текста, `m` - длина образца. Построение `pi` и проход по тексту амортизированно линейны: индекс `i` только растет на `1`, а переменная `j` увеличивается не более чем на `1` за шаг цикла `for` и строго убывает при каждом шаге внутреннего `while`, поэтому суммарное число итераций `while` не превышает числа итераций внешнего цикла.

### 4. Как работает восстановление по префикс-функции при несовпадении?
Если `text[i] != pattern[j]` и `j > 0`, то уже известно, что суффикс прочитанного текста длины `j` совпадает с `pattern[0..j-1]`. Максимальный собственный бордер этой совпавшей части имеет длину `pi[j - 1]`, поэтому мы переходим к `j = pi[j - 1]` и сразу сравниваем `text[i]` с `pattern[j]`, пропуская все заведомо неподходящие сдвиги.

### 5. В чём преимущество КМП перед наивным алгоритмом?
КМП гарантирует линейное время `O(n + m)` на любых входных данных, включая строки с длинными повторяющимися фрагментами, где наивный поиск деградирует до `O(n * m)`. Кроме того, КМП никогда не обращается к ранее прочитанным символам текста, что важно для потоковой обработки.

### 6. Какие контейнеры STL вы знаете? Какой контейнер когда лучше использовать?
- `vector`: выбор по умолчанию для списков, где нужен быстрый доступ по индексу и вставка в конец.
- `deque`: когда нужны быстрые вставки/удаления и в начало, и в конец.
- `list`: когда требуется частое удаление или вставка в середину при наличии итератора и не важна кэш-локальность.
- `set` / `map`: когда элементы или ключи должны храниться в отсортированном порядке (поиск за `O(log n)`).
- `unordered_set` / `unordered_map`: когда порядок не важен и нужен поиск в среднем за `O(1)`.
- `stack`, `queue`, `priority_queue`: для задач с дисциплинами LIFO, FIFO и приоритетным извлечением максимума/минимума.

### 7. В чём разница между vector и list?
`std::vector` хранит элементы в одном непрерывном блоке памяти: доступ по индексу `O(1)`, высокая скорость перебора за счет кэша процессора, но вставка/удаление в середине стоит `O(n)`. `std::list` реализован как двусвязный список: каждый элемент выделяется отдельно, доступ по индексу отсутствует (`O(n)`), зато вставка и удаление по известному итератору выполняются за `O(1)` без инвалидации итераторов остальных элементов.

### 8. В чём разница между set и unordered_set?
`std::set` строится на сбалансированном бинарном дереве поиска (обычно красно-черном), хранит элементы в отсортированном виде и работает за `O(log n)`. `std::unordered_set` основан на хеш-таблице, порядок элементов не определен, а поиск и вставка выполняются в среднем за `O(1)` (в худшем случае при коллизиях `O(n)`).

### 9. В чём разница между map и unordered_map?
Оба хранят пары `ключ - значение` с уникальными ключами, но `std::map` упорядочен по ключу (красно-черное дерево, `O(log n)`, поддерживает обход в отсортированном порядке и `lower_bound`), а `std::unordered_map` использует хеширование ключа (в среднем `O(1)`, требует хеш-функцию `std::hash<Key>` и сравнение `==`).

### 10. Как работают итераторы в STL?
Итератор обобщает понятие указателя и служит единым интерфейсом между контейнерами и алгоритмами: разыменование `*it` дает доступ к элементу, инкремент `++it` переходит к следующему элементу, а сравнение `it != container.end()` проверяет окончание диапазона. По возможностям итераторы делятся на категории от однонаправленных (`forward_iterator`) до произвольного доступа (`random_access_iterator`).

### 11. Какие алгоритмы STL вы знаете? Приведите примеры.
Сортировка (`std::sort`, `std::stable_sort`), поиск (`std::find`, `std::find_if`, `std::lower_bound`), подсчет и проверка (`std::count_if`, `std::all_of`), преобразование и фильтрация (`std::transform`, `std::copy_if`), удаление (`std::remove_if`, `std::unique`), числовые алгоритмы из `<numeric>` (`std::accumulate`), поиск экстремумов (`std::minmax_element`).

### 12. Что такое лямбда-выражения в C++? Как они применяются с алгоритмами STL?
Лямбда-выражение - это безымянная функция, объявляемая прямо в месте передачи аргумента (`[захват](параметры) { тело }`). В алгоритмах STL лямбды задают предикаты и компараторы на месте вызова, например: `sort(v.begin(), v.end(), [](const Student& a, const Student& b) { return a.second > b.second; });`.

### 13. Как удалить элементы из контейнера во время итерации?
При удалении элемента через `erase(it)` текущий итератор становится недействительным, поэтому нужно присваивать возвращаемый методом `erase` следующий валидный итератор:
```cpp
for (auto it = c.begin(); it != c.end(); ) {
    if (shouldRemove(*it)) it = c.erase(it);
    else ++it;
}
```

### 14. Что такое идиома erase-remove?
`std::remove` и `std::remove_if` не меняют физический размер последовательного контейнера, а сдвигают оставляемые элементы в начало и возвращают итератор на новый логический конец. Чтобы реально удалить хвост, этот итератор передают в метод `erase`: `v.erase(remove_if(v.begin(), v.end(), pred), v.end());`.

### 15. Как можно изменить порядок обхода контейнера?
Использовать обратные итераторы `rbegin()` и `rend()` для обхода с конца к началу, передавать собственный компаратор в `std::sort` / `std::set` / `std::map` (например, `std::greater<>`), либо применить `std::reverse` для переворота последовательности.

---

## Выводы

В ходе работы реализован алгоритм вычисления префикс-функции и алгоритм Кнута-Морриса-Пратта с поиском перекрывающихся вхождений (вариант 6). Экспериментальное сравнение показало полное совпадение найденных позиций с наивным алгоритмом и кратный выигрыш КМП на повторяющихся данных (до 63x быстрее при длине текста 40000 символов). На практике применены контейнеры и алгоритмы STL: выполнена сортировка студентов по баллам через `vector<pair<string, double>>` и `std::sort`, подсчитана статистика и отработано извлечение и сортировка записей из текста в консольном анализаторе.
