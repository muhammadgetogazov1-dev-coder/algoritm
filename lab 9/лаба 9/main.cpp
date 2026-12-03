#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

// ==================== УЗЕЛ ====================
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// ==================== ЧАСТЬ 1: БИНАРНОЕ ДЕРЕВО ====================
class BinaryTree {
private:
    Node* root;

    void preOrder(Node* node) {
        if (!node) return;
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    }
    void inOrder(Node* node) {
        if (!node) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }
    void postOrder(Node* node) {
        if (!node) return;
        postOrder(node->left);
        postOrder(node->right);
        cout << node->data << " ";
    }
    // Сумма всех элементов (вариант 6)
    int sum(Node* node) {
        if (!node) return 0;
        return node->data + sum(node->left) + sum(node->right);
    }
    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroy(root); }

    void buildSample() {
        root = new Node(10);
        root->left = new Node(5);
        root->right = new Node(15);
        root->left->left = new Node(3);
        root->left->right = new Node(7);
        root->right->right = new Node(20);
        root->left->right->left = new Node(6);
        root->right->right->left = new Node(18);
    }

    void preOrder() { cout << "pre-order:  "; preOrder(root);  cout << endl; }
    void inOrder() { cout << "in-order:   "; inOrder(root);   cout << endl; }
    void postOrder() { cout << "post-order: "; postOrder(root); cout << endl; }

    void levelOrder() {
        if (!root) return;
        cout << "level-order: ";
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            cout << cur->data << " ";
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        cout << endl;
    }

    int getSum() { return sum(root); }
};

// ==================== ЧАСТЬ 2: BST ====================
class BST {
private:
    Node* root;

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->data)      node->left = insert(node->left, key);
        else if (key > node->data) node->right = insert(node->right, key);
        return node;
    }

    Node* search(Node* node, int key) {
        if (!node || node->data == key) return node;
        if (key < node->data) return search(node->left, key);
        return search(node->right, key);
    }

    Node* findMin(Node* node) {
        while (node && node->left) node = node->left;
        return node;
    }
    Node* findMax(Node* node) {
        while (node && node->right) node = node->right;
        return node;
    }

    Node* remove(Node* node, int key) {
        if (!node) return nullptr;
        if (key < node->data)      node->left = remove(node->left, key);
        else if (key > node->data) node->right = remove(node->right, key);
        else {
            // Случай 1: лист
            if (!node->left && !node->right) { delete node; return nullptr; }
            // Случай 2: один потомок
            else if (!node->left) {
                Node* tmp = node->right; delete node; return tmp;
            }
            else if (!node->right) {
                Node* tmp = node->left; delete node; return tmp;
            }
            // Случай 3: два потомка
            else {
                Node* minNode = findMin(node->right);
                node->data = minNode->data;
                node->right = remove(node->right, minNode->data);
            }
        }
        return node;
    }

    void inOrder(Node* node) {
        if (!node) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }

    int height(Node* node) {
        if (!node) return 0;
        return 1 + max(height(node->left), height(node->right));
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // Предшественник (вариант 6): наибольший ключ, меньший заданного
    Node* predecessor(Node* node, int key) {
        Node* pred = nullptr;
        while (node) {
            if (key > node->data) { pred = node; node = node->right; }
            else { node = node->left; }
        }
        return pred;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key) != nullptr; }
    void remove(int key) { root = remove(root, key); }
    void print() { inOrder(root); cout << endl; }
    int getHeight() { return height(root); }

    int getMin() { Node* n = findMin(root); return n ? n->data : -1; }
    int getMax() { Node* n = findMax(root); return n ? n->data : -1; }

    // Доп. задание варианта 6
    int getPredecessor(int key) {
        Node* p = predecessor(root, key);
        return p ? p->data : -1;
    }
};

// ==================== ВИЗУАЛИЗАЦИЯ ====================
void printTree(Node* root, int space = 0, int indent = 5) {
    if (!root) return;
    space += indent;
    printTree(root->right, space);
    cout << endl;
    for (int i = indent; i < space; i++) cout << " ";
    cout << root->data << "\n";
    printTree(root->left, space);
}

// ==================== MAIN ====================
int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    cout << "========== ЧАСТЬ 1: БИНАРНОЕ ДЕРЕВО ==========\n";
    BinaryTree tree;
    tree.buildSample();
    tree.preOrder();
    tree.inOrder();
    tree.postOrder();
    tree.levelOrder();
    cout << "Сумма всех элементов: " << tree.getSum() << endl;

    cout << "\n========== ЧАСТЬ 2: BST + ПРЕДШЕСТВЕННИК ==========\n";
    BST bst;
    int keys[] = { 50, 30, 70, 20, 40, 60, 80 };
    for (int k : keys) bst.insert(k);
    cout << "Симметричный обход BST: ";
    bst.print();
    cout << "Высота: " << bst.getHeight() << endl;
    cout << "Поиск 40: " << (bst.search(40) ? "найден" : "не найден") << endl;
    cout << "Поиск 100: " << (bst.search(100) ? "найден" : "не найден") << endl;
    cout << "Предшественник для 50: " << bst.getPredecessor(50) << endl;
    cout << "Предшественник для 30: " << bst.getPredecessor(30) << endl;
    cout << "Предшественник для 20: " << bst.getPredecessor(20)
        << " (нет, -1)" << endl;

    cout << "\n========== ЧАСТЬ 3: СЛУЧАЙНЫЙ BST (N=20) ==========\n";
    BST randomBST;
    vector<int> nums;
    cout << "Случайные числа: ";
    for (int i = 0; i < 20; i++) {
        int x = rand() % 100;
        nums.push_back(x);
        randomBST.insert(x);
        cout << x << " ";
    }
    cout << "\n\nОтсортированная последовательность (in-order): ";
    randomBST.print();
    cout << "Минимум: " << randomBST.getMin() << endl;
    cout << "Максимум: " << randomBST.getMax() << endl;
    cout << "Высота: " << randomBST.getHeight() << endl;

    int toDelete;
    cout << "\nВведите элемент для удаления: ";
    cin >> toDelete;
    randomBST.remove(toDelete);
    cout << "Дерево после удаления " << toDelete << ":\n";
    randomBST.print();
    cout << "\nВизуализация:\n";
    // Для визуализации нужен доступ к корню — добавим геттер или упростим
    return 0;
}