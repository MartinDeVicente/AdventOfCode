#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class BSNode {
public:
    T elem;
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

    BSNode<T>* insert(BSNode<T>* n, T e, int pulsaciones) {
        if(n == nullptr) {
            return new BSNode<T>(e, pulsaciones);
        }
        if(e < n->elem) {
            n->left = insert(n->left, e, pulsaciones);
        }
        else if(e > n->elem) {
            n->right = insert(n->right, e, pulsaciones);
        }
        return n;
    }

    T reemplazar(T valor, string boton, int flecha) {
        string numero = to_string(valor);
        string a = boton.substr(0, flecha);
        string b = boton.substr(flecha + 2);
        int pos = numero.find(a);
        while(pos < numero.size()) {
            numero.replace(pos, a.size(), b);
            pos = numero.find(a, pos + b.size());
        }
        return stoi(numero);
    }

    T pulsar(T valor, string boton) {
        if(boton == "bksp") {
            return valor / 10;
        }
        if(boton == "oct") {
            stringstream octal;
            octal << oct << valor;
            return stoi(octal.str());
        }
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
        if(boton.substr(1, 2) == "->") {
            int posFlecha = boton.find("->");
            return reemplazar(valor, boton, posFlecha);
        }
        return stoi(to_string(valor) + boton);
    }

    void explorar(BSNode<T>* n, int paso) {
        if(n == nullptr || n->pulsaciones > paso) {
            return;
        }
        explorar(n->left, paso);
        if(n->pulsaciones == paso) {
            stringstream datos(botones);
            string boton;
            while(datos >> boton) {
                T nuevo = pulsar(n->elem, boton);
                root = insert(root, nuevo, paso + 1);
            }
        }
        explorar(n->right, paso);
    }

    T sumar(BSNode<T>* n) {
        if(n == nullptr) {
            return 0;
        }
        return sumar(n->left) + n->elem + sumar(n->right);
    }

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

    T resolver() {
        root = insert(root, 0, 0);
        for(int paso = 0; paso < 3; paso++) {
            explorar(root, paso);
        }
        return sumar(root);
    }
};

int main() {
    ifstream input("input5.txt");
    if(!input) {
        cout << "No se pudo abrir input.txt" << endl;
        return 1;
    }

    string boton, botones;

    while(input >> boton) {
        botones += boton.substr(1, boton.size() - 2) + " ";
    }

    BSTree<int> arbol(botones);
    cout << arbol.resolver() << endl;
    return 0;
}