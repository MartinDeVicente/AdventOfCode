#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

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

    T get(int pos) {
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
class Grafo {
private:
    ListLinked<T> ids;
    ListLinked<ListLinked<T>*> vecinos;

    int indice(T id) {
        int pos = ids.search(id);
        if(pos == -1) {
            pos = ids.size();
            ids.insert(pos, id);
            vecinos.insert(pos, new ListLinked<T>());
        }
        return pos;
    }

    void insertarBordes(ListLinked<T>& cola, bool* visitado) {
        for(int i = 0; i < ids.size(); i++) {
            int n = vecinos.get(i)->size();
            if(n == 2 || n == 3) {
                cola.insert(cola.size(), i);
                visitado[i] = true;
            }
        }
    }

public:
    ~Grafo() {
        while(vecinos.size() > 0) {
            delete vecinos.remove(0);
        }
    }

    void insertarArista(T id, T vecino) {
        int a = indice(id);
        int b = indice(vecino);
        if(vecinos.get(a)->search(b) == -1) {
            vecinos.get(a)->insert(0, b);
            vecinos.get(b)->insert(0, a);
        }
    }

    T obtenerLuzCentral() {
        bool* visitado = new bool[ids.size()]();
        ListLinked<T> cola;
        insertarBordes(cola, visitado);
        int actual = -1;
        while(cola.size() > 0) {
            actual = cola.remove(0);
            ListLinked<T>* lista = vecinos.get(actual);
            for(int i = 0; i < lista->size(); i++) {
                int vecino = lista->get(i);
                if(!visitado[vecino]) {
                    cola.insert(cola.size(), vecino);
                    visitado[vecino] = true;
                }
            }
        }
        delete[] visitado;
        return ids.get(actual);
    }
};

int main() {
    ifstream input("input6.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    Grafo<int> red;
    string linea;

    while(getline(input, linea)) {
        stringstream datos(linea);
        int id, vecino;
        char separador;
        datos >> id;
        while(datos >> separador >> vecino) {
            red.insertarArista(id, vecino);
        }
    }

    int centro = red.obtenerLuzCentral();
    cout << centro << endl;
    return 0;
}