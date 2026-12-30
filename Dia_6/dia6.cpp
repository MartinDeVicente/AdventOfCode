/*
Para poder ejecutar el programa con el input se debe tener el input en la misma carpeta que el código y que se llame 'input.txt'.
Para compilar en Linux: g++ dia6.cpp -o dia6
Para ejecutar en Linux: ./dia6
*/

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

// Implementamos ListLinked para poder implementar el grafo y el recorrido BFS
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

    // Insertamos un elemento en pos. En la cola usaremos la posición n para añadirlo al final
    void insert(int pos, T value) {
        if(pos < 0 || pos > n) {
            throw runtime_error("Posición inválida");
        }
        if(pos == 0) {
            // El nuevo nodo queda delante del que hasta ahora era el primero
            first = new Node<T>(value, first);
        }
        else {
            Node<T>* aux = first;
            // Nos quedamos en el nodo anterior a pos para poder enlazar el nuevo
            for(int i = 0; i < pos - 1; i++) {
                aux = aux->next;
            }
            aux->next = new Node<T>(value, aux->next);
        }
        n++;
    }

    // Recorremos la lista hasta encontrar el valor y devolvemos su posición, o -1 si no aparece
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

    // Para llegar a pos partimos del primer nodo y vamos siguiendo los enlaces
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

    // Quitamos el nodo de la posición indicada y devolvemos el dato que tenía guardado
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
            // Unimos el nodo anterior con el siguiente para que la lista siga conectada
            prev->next = eliminado->next;
        }
        T value = eliminado->data;
        delete eliminado;
        n--;
        return value;
    }
};

// Cada luz es un vértice del grafo y cada cable une dos luces
template <typename T>
class Grafo {
private:
    ListLinked<T> ids;
    // vecinos.get(i) guarda las posiciones de las luces conectadas a ids.get(i)
    ListLinked<ListLinked<int>*> vecinos;

    // Buscamos la posición del ID. Si la primera luz que leemos es la 57, su posición es 0
    int indice(T id) {
        int pos = ids.search(id);
        if(pos == -1) {
            // Si el ID es nuevo, le hacemos sitio en las dos listas
            pos = ids.size();
            ids.insert(pos, id);
            // La nueva luz empieza con su propia lista de vecinos vacía
            vecinos.insert(pos, new ListLinked<int>());
        }
        return pos;
    }

    // Metemos en la cola las luces del borde y las marcamos como visitadas desde el principio
    void insertarBordes(ListLinked<int>& cola, bool* visitado) {
        for(int i = 0; i < ids.size(); i++) {
            int n = vecinos.get(i)->size();
            // Las esquinas tienen 2 vecinos y el resto del borde tiene 3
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

    // Comprobamos si el cable ya estaba guardado
    void insertarArista(T id, T vecino) {
        int a = indice(id);
        int b = indice(vecino);
        // Si el cable es nuevo, añadimos cada luz a la lista de la otra
        if(vecinos.get(a)->search(b) == -1) {
            vecinos.get(a)->insert(0, b);
            vecinos.get(b)->insert(0, a);
        }
    }

    // Recorremos el grafo por capas con el BFS hasta llegar a la luz central
    T obtenerLuzCentral() {
        // Reservamos una marca por luz. Los paréntesis del final hacen que todas empiecen en false
        bool* visitado = new bool[ids.size()]();
        ListLinked<int> cola;
        // Empezamos el BFS desde todo el borde a la vez
        insertarBordes(cola, visitado);
        int actual = -1;
        while(cola.size() > 0) {
            // Sacamos por el principio y añadimos por el final para ir avanzando por capas
            actual = cola.remove(0);
            // Con get(actual) obtenemos el puntero a la lista de vecinos de esta luz
            ListLinked<int>* lista = vecinos.get(actual);
            for(int i = 0; i < lista->size(); i++) {
                int vecino = lista->get(i);
                if(!visitado[vecino]) {
                    cola.insert(cola.size(), vecino);
                    // Marcamos la luz al añadirla para que no entre dos veces en la cola
                    visitado[vecino] = true;
                }
            }
        }
        delete[] visitado;
        // En una cuadrícula de lado impar solo queda la luz central en la última capa
        // Pasamos de la posición de esa luz a su ID
        return ids.get(actual);
    }
};

int main() {
    // Abrimos el archivo para leerlo
    ifstream input("input.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    Grafo<int> red;
    string linea;

    // Leemos una línea cada vez porque cada luz puede tener una cantidad distinta de vecinos
    while(getline(input, linea)) {
        stringstream datos(linea);
        int id, vecino;
        char separador;
        datos >> id;
         // Ahora leemos cada separador y el vecino que le sigue
        while(datos >> separador >> vecino) {
            // El primer ID se mantiene para todos los vecinos de esta línea
            red.insertarArista(id, vecino);
        }
    }

    // Llamamos al método que resuelve el problema
    cout << red.obtenerLuzCentral() << endl;
    return 0;
}