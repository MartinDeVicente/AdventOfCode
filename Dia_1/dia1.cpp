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

    TableEntry() {
        key = "";
        value = 0;
    }

    TableEntry(string key, T value) {
        this->key = key;
        this->value = value;
    }

    friend bool operator==(const TableEntry<T> &te1, const TableEntry<T> &te2) {
		return te1.key == te2.key;
	}
};

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(T data, Node<T>* next = nullptr) {
        this->data = data;
        this->next = next;
    }
};

template <typename T>
class ListLinked {
private:
    Node<T>* first;
    int n;

public:
    ListLinked() {
        first = nullptr;
        n = 0;
    }

    ~ListLinked() {
        while(first != nullptr) {
            Node<T>* aux = first->next;
            delete first;
            first = aux;
        }
    }

    int size() {
        return n;
    }

    void insert(int pos, T value) {
        if(pos < 0 || pos > n) {
            throw runtime_error("Posición inválida");
        }

        if(pos == 0) {
            first = new Node<T>(value, first);
        }
        else {
            Node<T>* aux = first;
            for(int i = 0; i < pos - 1; i++) {
                aux = aux->next;
	        }
            aux->next = new Node<T>(value, aux->next);
        }
        n++;
    }

    int search(T value) {
        Node<T>* current = first;
        int pos = 0;
        while(current != nullptr) {
            if(current->data == value) {
                return pos;
            }
            current = current->next;
            pos++;
        }
        return -1;
    }

    T& get(int pos){
        if(pos < 0 || pos >= n) {
            throw runtime_error("Posición inválida");
        }
        Node<T>* aux = first;
        for(int i = 0; i < pos; i++) {
            aux = aux->next;
        }
        return aux->data;
    }

    T remove(int pos) {
        if(pos < 0 || pos >= n) {
            throw runtime_error("Posición inválida");
        }
        Node<T>* eliminado;
        if(pos == 0) {
            eliminado = first;
            first = first->next;
        }
        else {
            Node<T>* prev = first;
            for(int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            eliminado = prev->next;
            prev->next = eliminado->next;
        }
        T value = eliminado->data;
        delete eliminado;
        n--;
        return value;
    }
};

template <typename T>
class HashTable {
private:
    int n;
    int max;
    ListLinked<TableEntry<T>>* table;

    int hash(string key) {
		int suma = 0;
		for(int i = 0; i < key.size(); i++) {
			suma += key[i];
		}
		return suma % max;
	}

    void rehash() {
        int maxViejo = max;
        max = max * 2 + 1;
        ListLinked<TableEntry<T>>* nuevaTable = new ListLinked<TableEntry<T>>[max];
        for(int cubeta = 0; cubeta < maxViejo; cubeta++) {
            while(table[cubeta].size() > 0) {
                TableEntry<T> entry = table[cubeta].remove(0);
                nuevaTable[hash(entry.key)].insert(0, entry);
            }
        }
        delete[] table;
        table = nuevaTable;
    }

public:
    HashTable(int size) {
		max = size;
		n = 0;
		table = new ListLinked<TableEntry<T>>[size];
	}

    ~HashTable() {
        delete[] table;
    }

    bool contiene(string key) {
        int cubeta = hash(key);
        return table[cubeta].search(TableEntry<T>(key, 0)) != -1;
    }

    T& searchCubeta(string key) {
		int cubeta = hash(key);
		int pos = table[cubeta].search(TableEntry<T>(key, 0));
        if(pos == -1) {
            throw runtime_error("La clave no existe");
        }
        return table[cubeta].get(pos).value;
	}

    void insertCubeta(string key, T value) {
        int cubeta = hash(key);
		if(contiene(key)) {
			throw runtime_error("La clave ya existe");
        }
        table[cubeta].insert(0, TableEntry<T>(key, value));
        n++;
        if((n * 4) > (max * 3)) {
            rehash();
        }
    }

    int multiplicarTopIds() {
        TableEntry<T> primero, segundo, tercero;
        for(int indice = 0; indice < max; indice++) {
            for(int i = 0; i < table[indice].size(); i++) {
                TableEntry<T> actual = table[indice].get(i);
                if(actual.value > primero.value) {
                    tercero = segundo;
                    segundo = primero;
                    primero = actual;
                }
                else if(actual.value > segundo.value) {
                    tercero = segundo;
                    segundo = actual;
                }
                else if(actual.value > tercero.value) {
                    tercero = actual;
                }
            }
        }
        return stoi(primero.key) * stoi(segundo.key) * stoi(tercero.key);
    }
};

int main() {
    ifstream input("input1.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    HashTable<int> frecuencia(11);
    string id;

    while(input >> id) {
        if(frecuencia.contiene(id)) {
            frecuencia.searchCubeta(id)++;
        }
        else {
            frecuencia.insertCubeta(id, 1);
        }
    }

    cout << frecuencia.multiplicarTopIds() << endl;
    return 0;
}
