#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Nodo {
    string texto;
    int longitud;
    Nodo* izq;
    Nodo* der;

    Nodo(string s) {
        texto = s;
        longitud = s.length();
        izq = nullptr;
        der = nullptr;
    }

    Nodo(Nodo* izquierda, Nodo* derecha) {
        longitud = izquierda->longitud + derecha->longitud;
        izq = izquierda;
        der = derecha;
    }
};

char buscar(Nodo* nodo, int posicion) {
    if (nodo->izq == nullptr) {
        return nodo->texto[posicion - 1];
    }

    if (posicion <= nodo->izq->longitud) {
        return buscar(nodo->izq, posicion);
    }

    return buscar(nodo->der, posicion - nodo->izq->longitud);
}

void liberar(Nodo* nodo) {
    if (nodo == nullptr) return;
    liberar(nodo->izq);
    liberar(nodo->der);
    delete nodo;
}

int main(int argc, char* argv[]) {
    ifstream archivo("input.txt");
    if (!archivo) {
        cerr << "No se pudo abrir input.txt\n";
        return 1;
    }

    string etiqueta, semilla, palabra1, palabra2, palabra3, palabra4;
    int inicio, cantidad;

    archivo >> etiqueta >> semilla;
    archivo >> palabra1 >> palabra2 >> inicio;
    archivo >> palabra3 >> palabra4 >> cantidad;

    if (!archivo || etiqueta != "Seed:" || palabra1 != "Password"
        || palabra2 != "start:" || palabra3 != "Password"
        || palabra4 != "length:" || inicio < 1 || cantidad < 1) {
        cerr << "Formato incorrecto\n";
        return 1;
    }

    Nodo* raiz = new Nodo(semilla);
    int paso = 1;
    int fin = inicio + cantidad - 1;

    while (raiz->longitud < fin) {
        string bloque = "";
        for (int p = 2 * paso - 1; p >= paso; p--) {
            bloque += buscar(raiz, p);
        }

        Nodo* nuevo = new Nodo(bloque);
        raiz = new Nodo(raiz, nuevo);
        paso++;
    }

    string password = "";
    for (int p = inicio; p <= fin; p++) {
        password += buscar(raiz, p);
    }
    cout << "Password: " << password << endl;

    liberar(raiz);
    return 0;
}
