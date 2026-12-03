#include <iostream>
#include <vector>
#include <string>
using namespace std;

class HashTableLinear {
private:
    struct Entry {
        string key;
        int    value;
        bool   occupied;
        bool   deleted;      // для корректного remove (lazy deletion)
        Entry() : value(0), occupied(false), deleted(false) {}
    };

    vector<Entry> table;
    int capacity;
    int count;
    static constexpr double LOAD_FACTOR = 0.7;

    // Хеш-функция для строки: полиномиальный хеш * 31
    int hash(const string& key) const {
        unsigned long long h = 0;
        for (unsigned char c : key)
            h = (h * 31 + c) % capacity;
        return (int)h;
    }

    // Линейное пробирование: ищем позицию для вставки/поиска
    // return: индекс, где найден ключ, либо первая свободная/удалённая ячейка
    int probe(const string& key, bool forInsert) const {
        int idx = hash(key);
        int firstDeleted = -1;
        for (int i = 0; i < capacity; ++i) {
            int pos = (idx + i) % capacity;
            const Entry& e = table[pos];
            if (!e.occupied && !e.deleted) {
                return (firstDeleted != -1) ? firstDeleted : pos;
            }
            if (e.deleted) {
                if (firstDeleted == -1) firstDeleted = pos;
            }
            else if (e.key == key) {
                return pos;                       // нашли
            }
        }
        return firstDeleted;                      // либо -1, если нет места
    }

    void rehash() {
        vector<Entry> old = std::move(table);
        capacity *= 2;
        table.assign(capacity, Entry());
        count = 0;
        for (auto& e : old) {
            if (e.occupied && !e.deleted) insert(e.key, e.value);
        }
    }

public:
    HashTableLinear(int cap = 11) : capacity(cap), count(0) {
        table.assign(capacity, Entry());
    }

    void insert(const string& key, int value) {
        if ((double)(count + 1) / capacity > LOAD_FACTOR) rehash();
        int pos = probe(key, true);
        if (pos == -1) { rehash(); pos = probe(key, true); }
        Entry& e = table[pos];
        if (!e.occupied || e.deleted) ++count;
        e.key = key;
        e.value = value;
        e.occupied = true;
        e.deleted = false;
    }

    bool find(const string& key, int& result) const {
        int pos = probe(key, false);
        if (pos == -1) return false;
        const Entry& e = table[pos];
        if (e.occupied && !e.deleted && e.key == key) {
            result = e.value;
            return true;
        }
        return false;
    }

    bool remove(const string& key) {
        int pos = probe(key, false);
        if (pos == -1) return false;
        Entry& e = table[pos];
        if (e.occupied && !e.deleted && e.key == key) {
            e.deleted = true;       // lazy deletion — важно для линейного пробирования
            --count;
            return true;
        }
        return false;
    }

    int size() const { return count; }

    void print() const {
        for (int i = 0; i < capacity; ++i) {
            const Entry& e = table[i];
            cout << i << ": ";
            if (e.occupied && !e.deleted)
                cout << "(" << e.key << ", " << e.value << ")";
            else if (e.deleted)
                cout << "<deleted>";
            else
                cout << "—";
            cout << "\n";
        }
    }
};

int main() {
    HashTableLinear ht(11);

    ht.insert("apple", 10);
    ht.insert("banana", 20);
    ht.insert("cherry", 30);
    ht.insert("date", 40);
    ht.insert("elder", 50);

    cout << "=== Исходная таблица ===\n";
    ht.print();

    int v = 0;
    cout << "\nПоиск 'cherry': " << (ht.find("cherry", v) ? to_string(v) : "не найдено") << "\n";
    cout << "Поиск 'kiwi'  : " << (ht.find("kiwi", v) ? to_string(v) : "не найдено") << "\n";

    ht.remove("banana");
    cout << "\n=== После удаления 'banana' ===\n";
    ht.print();

    ht.insert("fig", 60);
    cout << "\n=== После вставки 'fig' ===\n";
    ht.print();

    return 0;
}