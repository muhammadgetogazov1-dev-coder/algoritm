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
            }
            else if (u != parent) {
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
            q.push({ start, -1 });

            while (!q.empty()) {
                int v = q.front().first;
                int parent = q.front().second;
                q.pop();

                for (int u = 0; u < V; ++u) {
                    if (adj[v][u] == 0) continue;

                    if (!visited[u]) {
                        visited[u] = true;
                        q.push({ u, v });
                    }
                    else if (u != parent) {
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