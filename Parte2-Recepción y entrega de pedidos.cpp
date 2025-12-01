#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

// ----------------- ESTRUCTURAS -----------------

struct NodoABB {
    int codCom;
    int cantidad;
    NodoABB *izq, *der;
};

struct Repartidor {
    int dni;
    char nombre[41];
    char patente[10];
    int zona;
    int tipoVehiculo;
};

struct Pedido {
    char domicilio[60];
    unsigned zona;
    unsigned codComercio;
    float volumen;
    float importe;
    int tipoVehiculo;
};

struct NodoCola {
    Pedido dato;
    NodoCola *sig;
};

struct NodoRep {
    Repartidor info;
    NodoCola *entregas;
    NodoRep *sig;
};

// ----------------- PROTOTIPOS -----------------

void iniciarMatriz(bool m[][14]);
void leerRepartidores(NodoRep *&lista, const char *archivo, int tipoVeh, bool m[][14]);
void agregarRepartidor(NodoRep *&lista, Repartidor r);

int clasificarVehiculo(float vol);
bool hayDisponible(int zona, int tipo, bool m[][14]);
Pedido cargarPedido(bool m[][14]);

void inicializarColas(NodoCola *mat[][14][2]);
void encolar(NodoCola *&pri, NodoCola *&ult, Pedido p);
Pedido desencolar(NodoCola *&pri, NodoCola *&ult);

NodoRep *encontrarRep(NodoRep *lista, int dni);
void insertarEntregaOrdenada(NodoRep *rep, Pedido p);

void mostrarReps(NodoRep *lista);
void mostrarEntregas(NodoRep *lista);

NodoABB *buscarNodo(NodoABB *raiz, int cod);
void insertarNodoABB(NodoABB *&raiz, int cod);
void recorrerIn(NodoABB *r);

// ----------------- MAIN -----------------

int main() {
    bool disponibilidad[4][14];
    NodoCola *colas[4][14][2];
    NodoRep *listaReps = NULL;
    NodoABB *arbol = NULL;

    iniciarMatriz(disponibilidad);
    inicializarColas(colas);

    const char *archivos[] = {"RepMoto.txt","RepAuto.txt","RepCamioneta.txt","RepCamion.txt"};

    for (int i = 0; i < 4; i++) {
        leerRepartidores(listaReps, archivos[i], i+1, disponibilidad);
    }

    int opcion;
    do {
        cout << "\n1) Cargar pedido\n2) Asignar pedido\n3) Mostrar entregas\n4) Salir\nOpcion: ";
        cin >> opcion;

        if (opcion == 1) {
            Pedido ped = cargarPedido(disponibilidad);
            if (ped.zona != 0) {
                encolar(colas[ped.tipoVehiculo-1][ped.zona-1][0], 
                        colas[ped.tipoVehiculo-1][ped.zona-1][1], ped);
                cout << "Pedido registrado correctamente.\n";
            }
        }
        else if (opcion == 2) {
            int dni;
            cout << "DNI del repartidor: ";
            cin >> dni;

            NodoRep *r = encontrarRep(listaReps, dni);

            if (!r) {
                cout << "Repartidor inexistente.\n";
            } else {
                int t = r->info.tipoVehiculo - 1;
                int z = r->info.zona - 1;

                if (colas[t][z][0] != NULL) {
                    Pedido ped = desencolar(colas[t][z][0], colas[t][z][1]);
                    insertarEntregaOrdenada(r, ped);

                    NodoABB *aux = buscarNodo(arbol, ped.codComercio);
                    if (aux)
                        aux->cantidad++;
                    else
                        insertarNodoABB(arbol, ped.codComercio);

                    cout << "Entrega asignada con exito.\n";
                } else {
                    cout << "No hay pedidos para este repartidor.\n";
                }
            }
        }
        else if (opcion == 3) {
            mostrarEntregas(listaReps);
        }

    } while (opcion != 4);

    cout << "\n--- Comercios y entregas ---\n";
    recorrerIn(arbol);

    return 0;
}

// ----------------- FUNCIONES -----------------

void iniciarMatriz(bool m[][14]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 14; j++)
            m[i][j] = false;
}

void inicializarColas(NodoCola *mat[][14][2]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 14; j++)
            mat[i][j][0] = mat[i][j][1] = NULL;
}

void leerRepartidores(NodoRep *&lista, const char *archivo, int tipoVeh, bool m[][14]) {
    FILE *f = fopen(archivo, "r");
    if (!f) return;

    Repartidor r;
    char ape[41];

    while (fscanf(f, "%d %40s %40s %s %d", &r.dni, r.nombre, ape, r.patente, &r.zona) == 5) {
        strcat(r.nombre, " ");
        strcat(r.nombre, ape);

        r.tipoVehiculo = tipoVeh;
        m[tipoVeh-1][r.zona-1] = true;

        agregarRepartidor(lista, r);
    }

    fclose(f);
}

void agregarRepartidor(NodoRep *&lista, Repartidor r) {
    NodoRep *n = new NodoRep;
    n->info = r;
    n->entregas = NULL;
    n->sig = NULL;

    NodoRep *act = lista, *ant = NULL;

    while (act && act->info.dni < r.dni) {
        ant = act;
        act = act->sig;
    }
    n->sig = act;

    if (ant) ant->sig = n;
    else lista = n;
}

int clasificarVehiculo(float v) {
    if (v < 0.005) return 1;
    if (v < 0.02) return 2;
    if (v < 8) return 3;
    return 4;
}

bool hayDisponible(int zona, int tipo, bool m[][14]) {
    return m[tipo-1][zona-1];
}

Pedido cargarPedido(bool m[][14]) {
    Pedido p;
    cout << "Zona (1-14): ";
    cin >> p.zona;

    if (p.zona < 1 || p.zona > 14) {
        cout << "Zona invalida.\n";
        p.zona = 0;
        return p;
    }

    cout << "Volumen: ";
    cin >> p.volumen;

    p.tipoVehiculo = clasificarVehiculo(p.volumen);

    if (!hayDisponible(p.zona, p.tipoVehiculo, m)) {
        cout << "No hay repartidores disponibles.\n";
        p.zona = 0;
        return p;
    }

    cout << "Codigo comercio: ";
    cin >> p.codComercio;

    cout << "Importe: ";
    cin >> p.importe;

    cout << "Domicilio: ";
    cin.ignore();
    cin.getline(p.domicilio, 60);

    return p;
}

void encolar(NodoCola *&pri, NodoCola *&ult, Pedido p) {
    NodoCola *n = new NodoCola;
    n->dato = p;
    n->sig = NULL;

    if (!pri) pri = n;
    else ult->sig = n;

    ult = n;
}

Pedido desencolar(NodoCola *&pri, NodoCola *&ult) {
    NodoCola *aux = pri;
    Pedido p = aux->dato;

    pri = pri->sig;
    if (!pri) ult = NULL;

    delete aux;
    return p;
}

NodoRep *encontrarRep(NodoRep *lista, int dni) {
    while (lista && lista->info.dni < dni)
        lista = lista->sig;

    if (lista && lista->info.dni == dni)
        return lista;

    return NULL;
}

void insertarEntregaOrdenada(NodoRep *rep, Pedido p) {
    NodoCola *n = new NodoCola;
    n->dato = p;
    n->sig = NULL;

    NodoCola *act = rep->entregas, *ant = NULL;

    while (act && act->dato.importe > p.importe) {
        ant = act;
        act = act->sig;
    }

    n->sig = act;
    if (ant) ant->sig = n;
    else rep->entregas = n;
}

void mostrarReps(NodoRep *lista) {
    while (lista) {
        cout << lista->info.dni << " - " << lista->info.nombre << " - Zona " 
             << lista->info.zona << " - Veh " << lista->info.tipoVehiculo << endl;
        lista = lista->sig;
    }
}

void mostrarEntregas(NodoRep *lista) {
    while (lista) {
        if (lista->entregas) {
            cout << "\nRepartidor " << lista->info.dni << " - " << lista->info.nombre << endl;

            NodoCola *aux = lista->entregas;
            while (aux) {
                cout << "Importe: " << aux->dato.importe
                     << " | Com: " << aux->dato.codComercio
                     << " | Vol: " << aux->dato.volumen
                     << " | Dom: " << aux->dato.domicilio << endl;
                aux = aux->sig;
            }
        }
        lista = lista->sig;
    }
}

NodoABB *buscarNodo(NodoABB *r, int cod) {
    while (r && r->codCom != cod) {
        if (cod < r->codCom) r = r->izq;
        else r = r->der;
    }
    return r;
}

void insertarNodoABB(NodoABB *&raiz, int cod) {
    NodoABB *n = new NodoABB;
    n->codCom = cod;
    n->cantidad = 1;
    n->izq = n->der = NULL;

    if (!raiz) {
        raiz = n;
        return;
    }

    NodoABB *act = raiz, *ant = NULL;

    while (act) {
        ant = act;
        if (cod < act->codCom) act = act->izq;
        else act = act->der;
    }

    if (cod < ant->codCom) ant->izq = n;
    else ant->der = n;
}

void recorrerIn(NodoABB *r) {
    if (!r) return;
    recorrerIn(r->izq);
    cout << r->codCom << " - " << r->cantidad << endl;
    recorrerIn(r->der);
}
