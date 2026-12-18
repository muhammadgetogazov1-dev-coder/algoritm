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
