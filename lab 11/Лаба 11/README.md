Лабораторная работа №11
Представление графов. DFS и BFS
Вариант 6

Цель работы
Изучить способы представления графов: матрица смежности и список смежности.

Освоить алгоритмы обхода графа: DFS и BFS.

Применить DFS и BFS для решения практической задачи — проверки наличия цикла.

Проанализировать сложность алгоритмов для выбранного способа представления.

Задание (вариант 6)
Часть 1. Реализовать граф со следующими характеристиками:

способ представления — матрица смежности;

тип графа — неориентированный;

особенность — взвешенный.

Часть 2. Реализовать обходы графа:

DFS (рекурсивный);

BFS;

задача — проверить наличие цикла.

Краткие теоретические сведения
Матрица смежности — квадратная матрица V × V, где элемент adj[i][j] хранит вес ребра между вершинами i и j.
Для неориентированного графа adj[i][j] = adj[j][i].
В данной работе 0 означает отсутствие ребра, положительное число — вес ребра.

DFS (поиск в глубину) — обход, при котором мы идём как можно глубже по каждому направлению, прежде чем возвращаться.
BFS (поиск в ширину) — обход по уровням: сначала все соседи текущей вершины, затем соседи соседей и т.д.

Проверка цикла в неориентированном графе через DFS:
если при обходе мы встречаем уже посещённую вершину, которая не является родителем текущей вершины, значит, найден цикл.

Реализация
Код программы (C++17) с настройкой корректного вывода русских символов:

cpp
#include <iostream>
#include <vector>
#include <queue>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// - матрица смежности;
// - неориентированный взвешенный граф;
// - DFS рекурсивный, BFS;
// - проверка наличия цикла.
//
// В матрице: 0 — ребра нет, положительное число — вес ребра.
class GraphMatrix {
private:
    int V;
    vector<vector<int>> adj;

    // Рекурсивный DFS: отмечаем вершину и идём во всех непосещённых соседей.
    void dfsRec(int v, vector<bool>& visited) {
        visited[v] = true;
        cout << v << " ";

        for (int u = 0; u < V; ++u) {
            if (adj[v][u] != 0 && !visited[u]) {
                dfsRec(u, visited);
            }
        }
    }

    // Проверка цикла для неориентированного графа.
    // parent нужен, чтобы не считать циклом возврат к родителю.
    bool dfsCycle(int v, int parent, vector<bool>& visited) {
        visited[v] = true;

        for (int u = 0; u < V; ++u) {
            if (adj[v][u] == 0) continue;

            if (!visited[u]) {
                if (dfsCycle(u, v, visited)) return true;
            } else if (u != parent) {
                // Уже посещённый сосед, который не является родителем,
                // означает наличие цикла.
                return true;
            }
        }
        return false;
    }

public:
    GraphMatrix(int vertices) : V(vertices) {
        adj.assign(V, vector<int>(V, 0));
    }

    // Для неориентированного графа вес пишется в обе клетки матрицы.
    void addEdge(int u, int v, int weight) {
        adj[u][v] = weight;
        adj[v][u] = weight;
    }

    void printMatrix() {
        cout << "Матрица смежности (веса):\n";
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                cout << adj[i][j] << "\t";
            }
            cout << "\n";
        }
    }

    void DFS(int start) {
        vector<bool> visited(V, false);
        dfsRec(start, visited);
    }

    // BFS: обрабатываем вершины по уровням через очередь.
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";

            for (int u = 0; u < V; ++u) {
                if (adj[v][u] != 0 && !visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
    }

    // Граф может быть несвязным, поэтому проверяем каждую компоненту.
    bool hasCycleDFS() {
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (dfsCycle(i, -1, visited)) return true;
            }
        }
        return false;
    }

    // Дополнительно: проверка цикла через BFS.
    // В очередь кладём пару {вершина, родитель}.
    bool hasCycleBFS() {
        vector<bool> visited(V, false);

        for (int start = 0; start < V; ++start) {
            if (visited[start]) continue;

            queue<pair<int, int>> q;
            visited[start] = true;
            q.push({start, -1});

            while (!q.empty()) {
                int v = q.front().first;
                int parent = q.front().second;
                q.pop();

                for (int u = 0; u < V; ++u) {
                    if (adj[v][u] == 0) continue;

                    if (!visited[u]) {
                        visited[u] = true;
                        q.push({u, v});
                    } else if (u != parent) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
};

int main() {
#ifdef _WIN32
    // Включаем UTF-8 в консоли Windows,
    // чтобы русские символы выводились нормально.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    // Настройка локали для корректной работы с русскими строками.
    setlocale(LC_ALL, "Russian");

    GraphMatrix g(6);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 1);
    g.addEdge(1, 2, 4);
    g.addEdge(2, 3, 5);
    g.addEdge(3, 4, 3);
    g.addEdge(4, 5, 2);

    g.printMatrix();

    cout << "\nDFS (рекурсивный) от 0: ";
    g.DFS(0);
    cout << "\n";

    cout << "BFS от 0: ";
    g.BFS(0);
    cout << "\n";

    cout << "Цикл (DFS): "
         << (g.hasCycleDFS() ? "есть" : "нет") << "\n";

    cout << "Цикл (BFS): "
         << (g.hasCycleBFS() ? "есть" : "нет") << "\n";

    return 0;
}
Примечание по кодировке: файл .cpp должен быть сохранён в UTF-8.
В Visual Studio: «Сохранить как» → «Сохранить с кодировкой» → UTF-8 с сигнатурой (65001).
В VS Code: в статус-баре выбрать UTF-8.
Если требуется Windows-1251, замените блок SetConsoleCP(CP_UTF8); SetConsoleOutputCP(CP_UTF8); на SetConsoleCP(1251); SetConsoleOutputCP(1251); и сохраните файл в кодировке Windows-1251.

Результаты работы
Для тестового графа с 6 вершинами:

рёбра: (0,1,2), (0,3,1), (1,2,4), (2,3,5), (3,4,3), (4,5,2);

матрица смежности:

text
0	2	0	1	0	0	
2	0	4	0	0	0	
0	4	0	5	0	0	
1	0	5	0	3	0	
0	0	0	3	0	2	
0	0	0	0	2	0	
Порядок обходов:

text
DFS (рекурсивный) от 0: 0 1 2 3 4 5 
BFS от 0: 0 1 3 2 4 5 
Цикл (DFS): есть
Цикл (BFS): есть
В графе действительно есть цикл, например:
0 → 1 → 2 → 3 → 0.

Анализ сложности
Для матрицы смежности размера V × V:

Память: O(V²);

DFS: O(V²), так как для каждой вершины просматривается вся строка матрицы;

BFS: O(V²), аналогично;

Проверка цикла через DFS: O(V²);

Проверка цикла через BFS: O(V²).

По сравнению со списком смежности матрица смежности проигрывает по памяти на разреженных графах, но удобна для плотных графов и быстрой проверки наличия ребра за O(1).

Вывод
В ходе лабораторной работы был реализован неориентированный взвешенный граф с использованием матрицы смежности. Освоены рекурсивный DFS и BFS. Решена задача проверки наличия цикла двумя способами: через DFS и через BFS. Проведён анализ сложности: для матрицы смежности основные операции обхода и проверки цикла имеют сложность O(V²).

