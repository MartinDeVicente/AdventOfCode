/*
Para poder ejecutar el programa con el input se debe tener el input en la misma carpeta que el código y que se llame 'input.txt'.
Para compilar en Linux: g++ dia5.cpp -o dia5
Para ejecutar en Linux: ./dia5
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

// Cada nodo guarda un número que ha aparecido en la pantalla del microondas
template <typename T>
class BSNode {
public:
    T elem;
    // Pulsaciones guarda cuántas pulsaciones hicieron falta para llegar a este número por primera vez
    int pulsaciones;
    BSNode<T>* left;
    BSNode<T>* right;

    BSNode(T elem, int pulsaciones) {
        this->elem = elem;
        this->pulsaciones = pulsaciones;
        left = nullptr;
        right = nullptr;
    }
};

template <typename T>
class BSTree {
private:
    BSNode<T>* root;
    string botones;

    // Colocamos los números menores a la izquierda y los mayores a la derecha
    BSNode<T>* insert(BSNode<T>* n, T e, int pulsaciones) {
        if(n == nullptr) {
            return new BSNode<T>(e, pulsaciones);
        }
        // Al volver de la llamada recursiva, enlazamos el subárbol con su padre
        if(e < n->elem) {
            n->left = insert(n->left, e, pulsaciones);
        }
        else if(e > n->elem) {
            n->right = insert(n->right, e, pulsaciones);
        }
        // Si el número ya estaba en el árbol, lo dejamos como está
        return n;
    }

    // Aplicamos la técnica correspondiente al pulsar el botón sobre el valor actual
    T pulsar(T valor, string boton) {
        if(boton == "bksp") {
            // La división entera entre 10 quita la última cifra
            return valor / 10;
        }
        if(boton == "oct") {
            stringstream octal;
            // Escribimos el valor en base 8 y luego leemos esas cifras como un número decimal
            octal << oct << valor;
            return stoi(octal.str());
        }
        // En botones como *7 o /2, substr(1) deja solo el número que va detrás del signo con substr
        if(boton[0] == '*') {
            return valor * stoi(boton.substr(1));
        }
        if(boton[0] == '/') {
            T divisor = stoi(boton.substr(1));
            if(divisor == 0) {
                throw runtime_error("No se puede dividir entre cero");
            }
            return valor / divisor;
        }
        // Buscamos dónde empieza la flecha para separar los dos números del botón
        int posFlecha = boton.find("->");
        // Si no se encuentra la flecha no se aplica este botón
        if(posFlecha != -1) {
            return reemplazar(valor, boton, posFlecha);
        }
        // Si el botón es un número, añadimos sus cifras a la derecha
        return stoi(to_string(valor) + boton);
    }

    // Cambiamos todas las veces que aparece a por b en el valor
    T reemplazar(T valor, string boton, int flecha) {
        string numero = to_string(valor);
        string a = boton.substr(0, flecha);
        // La flecha ocupa dos caracteres. Por eso b empieza en flecha + 2
        string b = boton.substr(flecha + 2);
        // pos indica en qué cifra empieza la coincidencia dentro del número de la pantalla
        int pos = numero.find(a);
        while(pos != -1) {
            numero.replace(pos, a.size(), b);
            // Seguimos buscando justo después de lo que acabamos de poner hasta que no encuentre a y devuelva -1
            pos = numero.find(a, pos + b.size());
        }
        return stoi(numero);
    }

    // Recorremos el árbol en inorden y probamos todos los botones en los nodos de esta ronda
    void explorar(BSNode<T>* n, int paso) {
        // Si el nodo es nuevo, sus hijos tampoco pueden ser de una ronda anterior
        if(n == nullptr || n->pulsaciones > paso) {
            return;
        }
        explorar(n->left, paso);
        // Aquí manda el número de pulsaciones, no la profundidad del nodo en el árbol
        if(n->pulsaciones == paso) {
            // Volvemos a leer los botones desde el principio para cada número
            stringstream datos(botones);
            string boton;
            while(datos >> boton) {
                // Todos los botones empiezan con el mismo valor. El resultado de uno no se pasa al siguiente
                T nuevo = pulsar(n->elem, boton);
                // Buscamos el sitio del resultado desde la raíz, aunque lo hayamos obtenido en otro nodo
                root = insert(root, nuevo, paso + 1);
            }
        }
        explorar(n->right, paso);
    }

    // Sumamos los dos subárboles y el valor del nodo. Una rama vacía suma 0
    T sumar(BSNode<T>* n) {
        if(n == nullptr) {
            return 0;
        }
        // Al recorrer el árbol en inorden, sumamos cada número una sola vez
        return sumar(n->left) + n->elem + sumar(n->right);
    }

    // Borramos los hijos antes que el padre para no perder los punteros que llevan a ellos
    void delete_cascade(BSNode<T>* n) {
        if(n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    BSTree(string botones) {
        root = nullptr;
        this->botones = botones;
    }

    ~BSTree() {
        delete_cascade(root);
    }

    // Generamos los valores alcanzables en tres rondas y sumamos los distintos
    T resolver() {
        // El 0 ya está en pantalla antes de pulsar ningún botón
        root = insert(root, 0, 0);
        for(int paso = 0; paso < 3; paso++) {
            explorar(root, paso);
        }
        return sumar(root);
    }
};

int main() {
    // Abrimos el archivo para leerlo
    ifstream input("input.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    // En boton leemos uno cada vez y en botones los vamos juntando
    string boton, botones;

    while(input >> boton) {
        // Quitamos los corchetes y dejamos un espacio para separar los botones
        botones += boton.substr(1, boton.size() - 2) + " ";
    }

    // Le pasamos todos los botones al constructor. La pantalla empieza en 0 al llamar a resolver
    BSTree<int> arbol(botones);
    // Llamamos al método que resuelve el problema
    cout << arbol.resolver() << endl;
    return 0;
}