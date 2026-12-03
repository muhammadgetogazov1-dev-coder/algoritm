#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int INF = 1000000000;

// =========================================================
// Структура для ребра (используется в Краскале)
// =========================================================
struct Edge {
    int u, v, weight;
    Edge(int u, int v, int weight) : u(u), v(v), weight(weight) {}

    // Оператор для сортировки рёбер по возрастанию веса
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// =========================================================
// СИСТЕМА НЕПЕРЕСЕКАЮЩИХСЯ МНОЖЕСТВ (DSU)
// =========================================================
class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i; // Изначально каждая вершина сама себе родитель
        }
    }

    // Поиск корня элемента с оптимизацией (сжатие путей)
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Рекурсивно сжимаем путь
        }
        return parent[x];
    }

    // Объединение двух множеств (по рангу)
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return; // Уже в одном множестве

        // Присоединяем дерево с меньшим рангом к дереву с большим
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

    // Проверка, находятся ли элементы в одном множестве
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};

// =========================================================
// КЛАСС ГРАФА
// =========================================================
class Graph {
private:
    int V; // Количество вершин
    vector<vector<pair<int, int> > > adj; // Список смежности для Прима
    vector<Edge> edges;                   // Список рёбер для Краскала

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }

    // Добавление неориентированного ребра
    void addEdge(int u, int v, int weight) {
        adj[u].push_back(make_pair(v, weight));
        adj[v].push_back(make_pair(u, weight));
        edges.push_back(Edge(u, v, weight));
    }

    // =========================================================
    // АЛГОРИТМ ПРИМА (с priority_queue, для плотного графа)
    // =========================================================
    void primMST(int startVertex) {
        vector<int> minEdge(V, INF);   // Минимальный вес ребра до вершины
        vector<bool> inMST(V, false);  // Включена ли вершина в MST
        vector<int> parent(V, -1);     // Родитель вершины в MST
        int totalWeight = 0;

        // Мин-куча: пары {вес, вершина}
        priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;

        minEdge[startVertex] = 0;
        pq.push(make_pair(0, startVertex));

        while (!pq.empty()) {
            int weight = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            // Если вершина уже в дереве, пропускаем
            if (inMST[u]) continue;

            inMST[u] = true;
            totalWeight += weight;

            // Обновляем соседей
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;

                // Если сосед не в дереве и ребро легче текущего минимума
                if (!inMST[v] && w < minEdge[v]) {
                    minEdge[v] = w;
                    parent[v] = u;
                    pq.push(make_pair(minEdge[v], v));
                }
            }
        }

        // Вывод результата
        cout << "--- Алгоритм Прима ---" << endl;
        cout << "Рёбра минимального остовного дерева:" << endl;
        for (int i = 0; i < V; ++i) {
            if (i != startVertex && parent[i] != -1) {
                cout << parent[i] << " - " << i << " (вес: " << minEdge[i] << ")" << endl;
            }
        }
        cout << "Общий вес MST: " << totalWeight << endl;
    }

    // =========================================================
    // АЛГОРИТМ КРАСКАЛА (с DSU, для плотного графа)
    // =========================================================
    void kruskalMST() {
        // Сортируем рёбра по весу
        sort(edges.begin(), edges.end());

        DSU dsu(V);
        int totalWeight = 0;
        int edgesUsed = 0;

        cout << "\n--- Алгоритм Краскала ---" << endl;
        cout << "Рёбра минимального остовного дерева (дороги для строительства):" << endl;

        // Проходим по отсортированным рёбрам
        for (size_t i = 0; i < edges.size(); ++i) {
            int u = edges[i].u;
            int v = edges[i].v;
            int w = edges[i].weight;

            // Если вершины в разных компонентах связности (нет цикла)
            if (!dsu.connected(u, v)) {
                dsu.unite(u, v);
                totalWeight += w;
                edgesUsed++;
                cout << " " << u << " - " << v << " (вес: " << w << ")" << endl;

                // Если добавили V-1 ребро, дерево построено
                if (edgesUsed == V - 1) break;
            }
        }

        // Проверка на связность графа (Часть 3 задания)
        if (edgesUsed == V - 1) {
            cout << "Минимальная стоимость: " << totalWeight << endl;
        }
        else {
            cout << "Граф не связный! Построен минимальный остовный лес." << endl;
        }
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    setlocale(LC_ALL, "Russian");

    // Создаём граф с 5 вершинами (0, 1, 2, 3, 4)
    Graph g(5);

    // Заполняем ПЛОТНЫЙ граф (9 рёбер из 10 возможных)
    // Формат: (вершина1, вершина2, вес)
    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 3);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 4);
    g.addEdge(1, 3, 5);
    g.addEdge(1, 4, 8);
    g.addEdge(2, 3, 1);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    cout << "=== ПОИСК МИНИМАЛЬНОГО ОСТОВНОГО ДЕРЕВА (Плотный граф) ===" << endl;

    // Запуск алгоритма Прима (начинаем с вершины 0)
    g.primMST(0);

    // Запуск алгоритма Краскала и решение задачи о прокладке сетей
    g.kruskalMST();

    return 0;
}