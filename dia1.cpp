#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class TableEntry {
public:
    string key;
    T value;

    TableEntry(string key, T value) : key(key), value(value) {}

    bool operator==(const TableEntry<T>& other) const {
        return key == other.key;
    }
};

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}
};

template <typename T>
class ListLinked {
private:
    Node<T>* first;
    int n;

public:
    ListLinked() : first(nullptr), n(0) {}

    ~ListLinked() {
        while (first != nullptr) {
            Node<T>* next = first->next;
            delete first;
            first = next;
        }
    }

    bool empty() const {
        return n == 0;
    }

    int size() const {
        return n;
    }

    void prepend(T value) {
        first = new Node<T>(value, first);
        n++;
    }

    int search(T value) const {
        Node<T>* current = first;
        int position = 0;

        while (current != nullptr) {
            if (current->data == value) {
                return position;
            }
            current = current->next;
            position++;
        }
        return -1;
    }

    T& at(int position) {
        if (position < 0 || position >= n) {
            throw out_of_range("Posición inválida");
        }

        Node<T>* current = first;
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        return current->data;
    }

    T remove(int position) {
        if (position < 0 || position >= n) {
            throw out_of_range("Posición inválida");
        }

        Node<T>* removed;
        if (position == 0) {
            removed = first;
            first = first->next;
        } else {
            Node<T>* previous = first;
            for (int i = 0; i < position - 1; i++) {
                previous = previous->next;
            }
            removed = previous->next;
            previous->next = removed->next;
        }

        T value = removed->data;
        delete removed;
        --n;
        return value;
    }
};

template <typename V>
class HashTable {
private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;

    int hash(const string& key, int size) const {
        unsigned int value = 0;
        for (char character : key) {
            value = value * 31 + static_cast<unsigned char>(character);
        }
        return static_cast<int>(value % size);
    }

    int hash(const string& key) const {
        return hash(key, max);
    }

    int position(const string& key, int bucketIndex) const {
        return table[bucketIndex].search(TableEntry<V>(key, V{}));
    }

    void rehash() {
        int newCapacity = max * 2 + 1;
        ListLinked<TableEntry<V>>* newTable =
            new ListLinked<TableEntry<V>>[newCapacity];

        for (int bucketIndex = 0; bucketIndex < max; bucketIndex++) {
            while (!table[bucketIndex].empty()) {
                TableEntry<V> entry = table[bucketIndex].remove(0);
                newTable[hash(entry.key, newCapacity)].prepend(entry);
            }
        }

        delete[] table;
        table = newTable;
        max = newCapacity;
    }

public:
    explicit HashTable(int size = 11) : n(0), max(size) {
        table = new ListLinked<TableEntry<V>>[max];
    }

    ~HashTable() {
        delete[] table;
    }

    int capacity() const {
        return max;
    }

    bool contains(const string& key) const {
        return position(key, hash(key)) != -1;
    }

    V& at(const string& key) {
        int bucketIndex = hash(key);
        int entryIndex = position(key, bucketIndex);
        if (entryIndex == -1) {
            throw runtime_error("No se ha encontrado la clave");
        }
        return table[bucketIndex].at(entryIndex).value;
    }

    ListLinked<TableEntry<V>>& bucket(int index) {
        return table[index];
    }

    void insert(const string& key, V value) {
        int bucketIndex = hash(key);
        if (position(key, bucketIndex) != -1) {
            throw runtime_error("La clave ya existe");
        }

        table[bucketIndex].prepend(TableEntry<V>(key, value));
        n++;

        if (n * 4 > max * 3) {
            rehash();
        }
    }
};

int main() {
    ifstream input("input.txt");
    if (!input) {
        cerr << "No se pudo abrir input.txt\n";
        return 1;
    }

    HashTable<int> frecuencia(11);
    string id;

    while (input >> id) {
        if (frecuencia.contains(id)) {
            frecuencia.at(id)++;
        } else {
            frecuencia.insert(id, 1);
        }
    }

    int topCounts[3] = {0, 0, 0};
    int topIds[3] = {0, 0, 0};

    for (int bucketIndex = 0; bucketIndex < frecuencia.capacity(); bucketIndex++) {
        ListLinked<TableEntry<int>>& bucket = frecuencia.bucket(bucketIndex);

        for (int i = 0; i < bucket.size(); i++) {
            TableEntry<int>& entry = bucket.at(i);
            int count = entry.value;
            int value = stoll(entry.key);

            if (count > topCounts[0]) {
                topCounts[2] = topCounts[1];
                topIds[2] = topIds[1];
                topCounts[1] = topCounts[0];
                topIds[1] = topIds[0];
                topCounts[0] = count;
                topIds[0] = value;
            } else if (count > topCounts[1]) {
                topCounts[2] = topCounts[1];
                topIds[2] = topIds[1];
                topCounts[1] = count;
                topIds[1] = value;
            } else if (count > topCounts[2]) {
                topCounts[2] = count;
                topIds[2] = value;
            }
        }
    }

    cout << topIds[0] * topIds[1] * topIds[2] << endl;
    return 0;
}
