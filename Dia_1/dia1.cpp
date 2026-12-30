/*
Para poder ejecutar el programa con el input se debe tener el input en la misma carpeta que el código y que se llame 'input.txt'.
Para compilar en Linux: g++ dia1.cpp -o dia1
Para ejecutar en Linux: ./dia1
*/

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

// En cada entrada guardamos el ID en key y las veces que aparece en value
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

    // Para saber si dos entradas son del mismo ID comparamos las claves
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

    // Insertamos en la posición que nos pasan. Si pos vale n, lo añadimos al final
    void insert(int pos, T value) {
        if(pos < 0 || pos > n) {
            throw runtime_error("Posición inválida");
        }

        if(pos == 0) {
            // El nuevo nodo pasa a ser el primero y apunta al que estaba antes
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

    // Buscamos la entrada por su ID y devolvemos su posición en la lista, o -1 si no está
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

    // Llegamos hasta pos y devolvemos una referencia a la entrada guardada en la lista, para poder modificarlo más adelante
    T& get(int pos) {
        if(pos < 0 || pos >= n) {
            throw runtime_error("Posición inválida");
        }
        Node<T>* aux = first;
        for(int i = 0; i < pos; i++) {
            aux = aux->next;
        }
        return aux->data;
    }

    // Sacamos una entrada de la lista y devolvemos su contenido para poder cambiarla de cubeta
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
            // El nodo anterior se salta el que vamos a borrar y apunta al siguiente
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
    // Si varios IDs caen en la misma cubeta, los guardamos en una lista para solucionar las colisiones
    ListLinked<TableEntry<T>>* table;

    // Sumamos los códigos de los caracteres del ID y dividimos entre max. El resto de la división nos da la cubeta
    int hash(string key) {
        int suma = 0;
        for(int i = 0; i < key.size(); i++) {
            suma += key[i];
        }
        return suma % max;
    }

    // Creamos una tabla más grande en caso de que nos quedemos sin espacio y pasamos a ella los IDs con sus frecuencias
    void rehash() {
        int maxViejo = max;
        // Recorremos las cubetas antiguas con maxViejo y calculamos las nuevas con max
        max = max * 2 + 1; // Usamos +1 para que sean números impares
        ListLinked<TableEntry<T>>* nuevaTable = new ListLinked<TableEntry<T>>[max];
        for(int cubeta = 0; cubeta < maxViejo; cubeta++) {
            while(table[cubeta].size() > 0) {
                // Sacamos siempre el primero porque, al quitarlo, el siguiente pasa a la posición 0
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

    // El 0 que usamos para buscar da igual, ya que el operador == solo compara la clave
    bool contiene(string key) {
        int cubeta = hash(key);
        return table[cubeta].search(TableEntry<T>(key, 0)) != -1;
    }

    // Primero localizamos la cubeta y después buscamos el ID dentro de su lista
    T& searchCubeta(string key) {
        int cubeta = hash(key);
        int pos = table[cubeta].search(TableEntry<T>(key, 0));
        if(pos == -1) {
            throw runtime_error("La clave no existe");
        }
        // Devolvemos la frecuencia por referencia para poder hacer ++ desde el main
        return table[cubeta].get(pos).value;
    }

    // Añadimos el ID al principio de su cubeta. La variable n cuenta los IDs distintos
    void insertCubeta(string key, T value) {
        int cubeta = hash(key);
        if(contiene(key)) {
            throw runtime_error("La clave ya existe");
        }
        table[cubeta].insert(0, TableEntry<T>(key, value));
        n++;
        // Si la tabla está más del 75% llena, ampliamos la tabla con rehash
        if((n * 4) > (max * 3)) {
            rehash();
        }
    }

    // Buscamos los tres IDs que más se repiten y devolvemos su producto
    int multiplicarTopIds() {
        TableEntry<T> primero, segundo, tercero;
        // Nos quedamos con los tres más frecuentes sin ordenar toda la tabla
        for(int indice = 0; indice < max; indice++) {
            for(int i = 0; i < table[indice].size(); i++) {
                TableEntry<T> actual = table[indice].get(i);
                if(actual.value > primero.value) {
                    // Si cambia el primero, movemos antes el segundo al tercer puesto para no perderlo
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
        // Usamos stoi ya que la clave del TableEntry es un string por lo que lo pasamos a int para multipicarlos
        return stoi(primero.key) * stoi(segundo.key) * stoi(tercero.key);
    }
};

int main() {
    // Abrimos el archivo para leerlo
    ifstream input("input.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    // El 11 es el número inicial de cubetas ya que es número primo. La tabla irá creciendo si hace falta
    HashTable<int> frecuencia(11);
    string id;

    // La primera vez guardamos un 1 y a partir de ahí vamos sumando
    while(input >> id) {
        if(frecuencia.contiene(id)) {
            // El ++ se aplica al contador que está en la tabla
            frecuencia.searchCubeta(id)++;
        }
        else {
            frecuencia.insertCubeta(id, 1);
        }
    }

    // Llamamos al método que resuelve el problema
    cout << frecuencia.multiplicarTopIds() << endl;
    return 0;
}
