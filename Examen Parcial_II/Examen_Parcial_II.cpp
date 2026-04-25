#include <iostream>
using namespace std;

struct NodoSimple {
    int dato;
    NodoSimple* siguiente;
};

struct NodoPila {
    int dato;
    NodoPila* siguiente;
};

struct NodoCola {
    int dato;
    NodoCola* siguiente;
};

struct NodoDoble {
    int dato;
    string tipo;
    int orden;
    NodoDoble* siguiente;
    NodoDoble* anterior;
};

struct NodoBST {
    int dato;
    NodoBST* izquierdo;
    NodoBST* derecho;
};

NodoPila* pila = NULL;
NodoCola* frente = NULL;
NodoCola* fin = NULL;
NodoSimple* lista = NULL;
NodoDoble* hHead = NULL;
NodoDoble* hTail = NULL;
NodoBST* raiz = NULL;

int orden = 1;

int pares = 0, impares = 0, negativos = 0, ceros = 0;
int mayor = -999999, menor = 999999;

void nombre() {
    cout << "\nEstudiante: Josue Flores\n";
}

void push(int v) {
    NodoPila* n = new NodoPila;
    n->dato = v;
    n->siguiente = pila;
    pila = n;
}

void encolar(int v) {
    NodoCola* n = new NodoCola;
    n->dato = v;
    n->siguiente = NULL;

    if (frente == NULL) frente = fin = n;
    else {
        fin->siguiente = n;
        fin = n;
    }
}

void insertarLista(int v) {
    NodoSimple* n = new NodoSimple;
    n->dato = v;
    n->siguiente = lista;
    lista = n;
}

void insertarHistorial(int v, string t) {
    NodoDoble* n = new NodoDoble;
    n->dato = v;
    n->tipo = t;
    n->orden = orden++;
    n->siguiente = NULL;
    n->anterior = hTail;

    if (hTail != NULL) hTail->siguiente = n;
    else hHead = n;

    hTail = n;
}

void insertarBST(NodoBST*& r, int v) {
    if (r == NULL) {
        NodoBST* n = new NodoBST;
        n->dato = v;
        n->izquierdo = n->derecho = NULL;
        r = n;
        return;
    }

    if (v < r->dato) insertarBST(r->izquierdo, v);
    else insertarBST(r->derecho, v);
}

void liberarBST(NodoBST*& r) {
    if (r != NULL) {
        liberarBST(r->izquierdo);
        liberarBST(r->derecho);
        delete r;
        r = NULL;
    }
}

void inOrden(NodoBST* r) {
    if (r != NULL) {
        inOrden(r->izquierdo);
        cout << r->dato << " ";
        inOrden(r->derecho);
    }
}

void preOrden(NodoBST* r) {
    if (r != NULL) {
        cout << r->dato << " ";
        preOrden(r->izquierdo);
        preOrden(r->derecho);
    }
}

void postOrden(NodoBST* r) {
    if (r != NULL) {
        postOrden(r->izquierdo);
        postOrden(r->derecho);
        cout << r->dato << " ";
    }
}

bool buscarBST(NodoBST* r, int v) {
    if (r == NULL) return false;
    if (r->dato == v) return true;

    if (v < r->dato) return buscarBST(r->izquierdo, v);
    else return buscarBST(r->derecho, v);
}

void mostrarPila() {
    NodoPila* t = pila;
    while (t != NULL) {
        cout << t->dato << " -> ";
        t = t->siguiente;
    }
    cout << "NULL\n";
}

void mostrarCola() {
    NodoCola* t = frente;
    while (t != NULL) {
        cout << t->dato << " -> ";
        t = t->siguiente;
    }
    cout << "NULL\n";
}

void mostrarLista() {
    NodoSimple* t = lista;
    while (t != NULL) {
        cout << t->dato << " -> ";
        t = t->siguiente;
    }
    cout << "NULL\n";
}

void mostrarHistorial() {
    NodoDoble* t = hHead;
    while (t != NULL) {
        cout << t->orden << ". " << t->dato << " -> " << t->tipo << endl;
        t = t->siguiente;
    }
}

void ingresar() {
    int n, v;
    cout << "Cantidad: ";
    cin >> n;

    if (n <= 0) return;

    for (int i = 0; i < n; i++) {
        cout << "Valor: ";
        cin >> v;

        if (v == 0) {
            ceros++;
        }
        else if (v > 0) {
            if (v % 2 == 0) {
                encolar(v);
                insertarHistorial(v, "COLA");
                pares++;
            } else {
                push(v);
                insertarHistorial(v, "PILA");
                impares++;
            }
        }
        else {
            insertarLista(v);
            insertarHistorial(v, "LISTA");
            negativos++;
        }

        if (v != 0) {
            if (v > mayor) mayor = v;
            if (v < menor) menor = v;
        }
    }

    nombre();
}

void construirBST() {
    liberarBST(raiz);

    NodoDoble* t = hHead;
    while (t != NULL) {
        if (t->dato > 0) insertarBST(raiz, t->dato);
        t = t->siguiente;
    }

    cout << "\nInOrden: "; inOrden(raiz);
    cout << "\nPreOrden: "; preOrden(raiz);
    cout << "\nPostOrden: "; postOrden(raiz);
    cout << endl;

    nombre();
}

void eliminarNeg() {
    NodoSimple* t = lista;
    NodoSimple* ant = NULL;
    int c = 0;

    while (t != NULL) {
        if (abs(t->dato) < 10) {
            if (t == lista) {
                lista = t->siguiente;
                delete t;
                t = lista;
            } else {
                ant->siguiente = t->siguiente;
                delete t;
                t = ant->siguiente;
            }
            c++;
        } else {
            ant = t;
            t = t->siguiente;
        }
    }

    cout << "Eliminados: " << c << endl;
    nombre();
}

void stats() {
    cout << "Pares: " << pares << endl;
    cout << "Impares: " << impares << endl;
    cout << "Negativos: " << negativos << endl;
    cout << "Ceros: " << ceros << endl;
    cout << "Total: " << pares + impares + negativos << endl;
    cout << "Mayor: " << mayor << endl;
    cout << "Menor: " << menor << endl;

    nombre();
}

void reorganizar() {
    liberarBST(raiz);

    NodoSimple* l1 = NULL;
    NodoSimple* l2 = NULL;

    while (pila != NULL) {
        NodoSimple* n = new NodoSimple;
        n->dato = pila->dato;
        n->siguiente = l1;
        l1 = n;

        NodoPila* aux = pila;
        pila = pila->siguiente;
        delete aux;
    }

    while (frente != NULL) {
        NodoSimple* n = new NodoSimple;
        n->dato = frente->dato;
        n->siguiente = l2;
        l2 = n;

        NodoCola* aux = frente;
        frente = frente->siguiente;
        delete aux;
    }

    cout << "Lista 1: ";
    NodoSimple* t = l1;
    while (t != NULL) {
        cout << t->dato << " ";
        insertarBST(raiz, t->dato);
        t = t->siguiente;
    }

    cout << "\nLista 2: ";
    t = l2;
    while (t != NULL) {
        cout << t->dato << " ";
        insertarBST(raiz, t->dato);
        t = t->siguiente;
    }
    cout << endl;

    nombre();
}

void liberarTodo() {
    while (pila != NULL) {
        NodoPila* aux = pila;
        pila = pila->siguiente;
        delete aux;
    }

    while (frente != NULL) {
        NodoCola* aux = frente;
        frente = frente->siguiente;
        delete aux;
    }

    while (lista != NULL) {
        NodoSimple* aux = lista;
        lista = lista->siguiente;
        delete aux;
    }

    while (hHead != NULL) {
        NodoDoble* aux = hHead;
        hHead = hHead->siguiente;
        delete aux;
    }

    liberarBST(raiz);
}

int main() {
    int op, v;

    do {
        cout << "\n1.Ingresar\n2.Pila\n3.Cola\n4.Lista\n5.Historial\n6.BST\n7.Eliminar\n8.Buscar\n9.Stats\n10.Reorganizar\n11.Salir\nOpcion: ";
        cin >> op;

        switch (op) {
            case 1: ingresar(); break;
            case 2: mostrarPila(); nombre(); break;
            case 3: mostrarCola(); nombre(); break;
            case 4: mostrarLista(); nombre(); break;
            case 5: mostrarHistorial(); nombre(); break;
            case 6: construirBST(); break;
            case 7: eliminarNeg(); break;
            case 8:
                cout << "Valor: ";
                cin >> v;
                cout << (buscarBST(raiz, v) ? "Si\n" : "No\n");
                nombre();
                break;
            case 9: stats(); break;
            case 10: reorganizar(); break;
        }

    } while (op != 11);

    cout << "Saliendo...\n";
    nombre();

    liberarTodo();
    return 0;
}