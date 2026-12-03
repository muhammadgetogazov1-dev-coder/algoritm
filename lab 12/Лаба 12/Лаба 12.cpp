#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Большое число, обозначающее бесконечность.
// Используем целое число, чтобы избежать предупреждения о преобразовании double в int.
const int INF = 1000000000;

class Graph {
private:
    int V; // Количество вершин
    // Список смежности. Пробел между "> >" нужен для старых стандартов C++
    vector<vector<pair<int, int> > > adj;

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }

    // Добавление неориентированного ребра (в обе стороны)
    void addEdge(int u, int v, int weight) {
        adj[u].push_back(make_pair(v, weight));
        adj[v].push_back(make_pair(u, weight));
    }

    // =========================================================
    // АЛГОРИТМ ДЕЙКСТРЫ (Вариант 6: с priority_queue и путями)
    // =========================================================
    // Возвращает пару: массив расстояний и массив предыдущих вершин для путей
    pair<vector<int>, vector<int> > dijkstraWithPath(int start) {
        vector<int> dist(V, INF); // Изначально расстояния до всех вершин бесконечны
        vector<int> prev(V, -1);  // Предыдущая вершина в кратчайшем пути

        // Мин-куча (приоритетная очередь). 
        // greater<> делает так, что наверху всегда пара с наименьшим расстоянием.
        priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;

        dist[start] = 0; // Расстояние до самой себя равно 0
        pq.push(make_pair(0, start)); // Кладём в очередь {расстояние, вершина}

        while (!pq.empty()) {
            int d = pq.top().first;  // Текущее минимальное расстояние
            int u = pq.top().second; // Текущая вершина
            pq.pop();                // Извлекаем её из очереди

            // Если извлечённое расстояние больше уже записанного в dist,
            // значит, эта запись устарела (мы нашли более короткий путь ранее). Пропускаем.
            if (d > dist[u]) continue;

            // Перебираем всех соседей вершины u
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;  // Соседняя вершина
                int w = adj[u][i].second; // Вес ребра до неё

                // Релаксация: если путь через u короче, чем текущий известный до v
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w; // Обновляем кратчайшее расстояние
                    prev[v] = u;           // Запоминаем, что пришли в v из u
                    pq.push(make_pair(dist[v], v)); // Добавляем v в очередь
                }
            }
        }

        return make_pair(dist, prev);
    }

    // Восстановление пути с использованием массива prev
    vector<int> getPath(int start, int end, const vector<int>& prev) {
        vector<int> path;
        // Если prev[end] == -1 и это не стартовая вершина, значит пути не существует
        if (prev[end] == -1 && start != end) return path;

        // Идём от конца к началу, собирая вершины
        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        // Разворачиваем путь, чтобы он шёл от start до end
        reverse(path.begin(), path.end());
        return path;
    }

    // =========================================================
    // АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА
    // =========================================================
    // Возвращает пару: матрицу расстояний и матрицу next для восстановления путей
    pair<vector<vector<int> >, vector<vector<int> > > floydWarshallWithPath() {
        vector<vector<int> > dist(V, vector<int>(V, INF));
        vector<vector<int> > next(V, vector<int>(V, -1));

        for (int i = 0; i < V; ++i) {
            dist[i][i] = 0; // Расстояние от вершины до самой себя равно 0
        }

        // Инициализация матриц на основе списка смежности
        for (int u = 0; u < V; ++u) {
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (w < dist[u][v]) {
                    dist[u][v] = w;
                    next[u][v] = v; // Следующая вершина на пути из u в v - это сама v
                }
            }
        }

        // Основной тройной цикл алгоритма
        // k - промежуточная вершина, i - начало, j - конец
        for (int k = 0; k < V; ++k) {
            for (int i = 0; i < V; ++i) {
                for (int j = 0; j < V; ++j) {
                    // Если пути i->k и k->j существуют
                    if (dist[i][k] != INF && dist[k][j] != INF) {
                        // Если путь через вершину k короче прямого пути i->j
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                            next[i][j] = next[i][k]; // Обновляем маршрут
                        }
                    }
                }
            }
        }

        return make_pair(dist, next);
    }

    // Восстановление пути по матрице next
    vector<int> getPathFloyd(int u, int v, const vector<vector<int> >& next) {
        if (next[u][v] == -1) return vector<int>(); // Пути нет

        vector<int> path;
        path.push_back(u);
        // Пока не дошли до конечной вершины v, прыгаем по матрице next
        while (u != v) {
            u = next[u][v];
            path.push_back(u);
        }
        return path;
    }
};

int main() {
#ifdef _WIN32
    // Настройка кодировки консоли Windows для вывода русских символов
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    setlocale(LC_ALL, "Russian");

    // Создаём граф с 5 вершинами (0, 1, 2, 3, 4)
    Graph g(5);

    // Заполняем граф рёбрами (вершина1, вершина2, вес)
    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 2);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 1);

    cout << "=== Алгоритм Дейкстры (priority_queue, с восстановлением пути) ===" << endl;

    // Вызываем Дейкстру. Результат — это pair (пара).
    // Так как стандарт старый, используем .first и .second вместо auto [dist, prev]
    pair<vector<int>, vector<int> > resultDijkstra = g.dijkstraWithPath(0);
    vector<int> dist = resultDijkstra.first;
    vector<int> prev = resultDijkstra.second;

    cout << "Расстояния от вершины 0:" << endl;
    for (int i = 0; i < 5; ++i) {
        cout << "До " << i << ": " << dist[i] << " (путь: ";
        // Восстанавливаем путь
        vector<int> path = g.getPath(0, i, prev);
        for (size_t j = 0; j < path.size(); ++j) {
            cout << path[j] << " ";
        }
        cout << ")" << endl;
    }

    cout << "\n=== Алгоритм Флойда-Уоршелла ===" << endl;

    // Вызываем Флойда-Уоршелла
    pair<vector<vector<int> >, vector<vector<int> > > resultFloyd = g.floydWarshallWithPath();
    vector<vector<int> > distFW = resultFloyd.first;
    vector<vector<int> > next = resultFloyd.second;

    cout << "Кратчайшие пути между всеми парами:" << endl;
    // Выводим только верхний треугольник матрицы (i < j), так как граф неориентированный
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            cout << i << " -> " << j << ": расстояние = " << distFW[i][j];
            vector<int> path = g.getPathFloyd(i, j, next);
            cout << ", путь: ";
            for (size_t k = 0; k < path.size(); ++k) {
                cout << path[k] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}