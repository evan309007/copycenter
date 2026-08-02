#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// STRUCTS

// estructura de los cuadernillos
struct Cuadernillo {
    int folio;              
    string materia;        
    int cantidad;
    double precioUnitario;
    bool maquilado;
    Cuadernillo *sig; 
};

// estructura de los datos del alumno
struct Alumno {
    int id;
    string nombre;
    string plantel;
    string grupo;
    double abono;
    Cuadernillo *cuadernillos;  
    Alumno *sig;                
};

// Nodo cuadernillos pendientes de maquilar
struct NodoCola {
    Alumno *alumno;              
    Cuadernillo *cuadernillo;    // puntero al cuadernillo pendiente
    NodoCola *sig;
};

// Nodo del arbol de historial cuadernillos maquilados
struct NodoHistorial {
    Alumno *alumno;
    Cuadernillo *cuadernillo;
    int folio;                  
    NodoHistorial *izq;
    NodoHistorial *der;
};

// VARIABLES GLOBALES

Alumno *listaAlumnos = NULL;           // cabecera del registro general de alumnos
NodoCola *inicioCola = NULL;           // frente de la cola de produccion
NodoCola *finCola = NULL;              // final de la cola de produccion
NodoHistorial *raizHistorial = NULL;   // raiz del arbol de historial
int contadorAlumnos = 1;
int contadorFolio = 1;


// Suma el costo de todos los cuadernillos de un alumno
double calcularCostoTotal(Alumno *a) {
    double total = 0;
    Cuadernillo *actual = a->cuadernillos;
    while (actual != NULL) {
        total += actual->cantidad * actual->precioUnitario;
        actual = actual->sig;
    }
    return total;
}

// Deuda
double calcularDeuda(Alumno *a) {
    return calcularCostoTotal(a) - a->abono;
}

// Busca un alumno por su ID
Alumno* buscarAlumno(int id) {
    Alumno *actual = listaAlumnos;
    while (actual != NULL) {
        if (actual->id == id) return actual;
        actual = actual->sig;
    }
    return NULL;
}

// FUNCIONES

// Agrega un cuadernillo a la cola de produccion
void addCuadernillo(Alumno *alumno, Cuadernillo *cuadernillo) {
    NodoCola *nuevo = new NodoCola;
    nuevo->alumno = alumno;
    nuevo->cuadernillo = cuadernillo;
    nuevo->sig = NULL;

    if (inicioCola == NULL) {
        inicioCola = nuevo;
        finCola = nuevo;
    } else {
        finCola->sig = nuevo;
        finCola = nuevo;
    }
}
// FUNCIONES - REGISTRO DE ALUMNOS Y CUADERNILLOS

// Registra un alumno nuevo y le agrega uno o varios cuadernillos
void registrarAlumno() {
    Alumno *nuevo = new Alumno;
    nuevo->id = contadorAlumnos++;
    nuevo->cuadernillos = NULL;
    nuevo->sig = NULL;
    system("cls");
    cout << "\n ================== Registrar nuevo pedido ==================\n\n";
    cin.ignore();
    cout << " Nombre del alumno: ";
    getline(cin, nuevo->nombre);
    cout << " Plantel: ";
    getline(cin, nuevo->plantel);
    cout << " Grupo (ej. 3A): ";
    getline(cin, nuevo->grupo);
    cout << " Abono inicial ($): ";
    cin >> nuevo->abono;

    // Se agregan los cuadernillos necesarios
    char otro = 's';
    Cuadernillo *ultimoCuadernillo = NULL;

    while (otro == 's' || otro == 'S') {
        Cuadernillo *c = new Cuadernillo;
        c->folio = contadorFolio++;
        c->maquilado = false;
        c->sig = NULL;

        cin.ignore();
        cout << "cuadernillo: ";
        getline(cin, c->materia);
        cout << "Cantidad: ";
        cin >> c->cantidad;
        cout << "Precio unitario ($): ";
        cin >> c->precioUnitario;

        // Se enlaza al final de la lista de cuadernillos del alumno
        if (nuevo->cuadernillos == NULL) {
            nuevo->cuadernillos = c;
        } else {
            ultimoCuadernillo->sig = c;
        }
        ultimoCuadernillo = c;

        // Cada cuadernillo entra a la cola de produccion
        addCuadernillo(nuevo, c);

        cout << "\nCuadernillo folio #" << c->folio << " agregado correctamente.\n";
        cout << "\n¿Agregar otro cuadernillo para este alumno? (s/n): ";
        cin >> otro;
    }

    // Se agrega el alumno al final del registro
    if (listaAlumnos == NULL) {
        listaAlumnos = nuevo;
    } else {
        Alumno *actual = listaAlumnos;
        while (actual->sig != NULL) actual = actual->sig;
        actual->sig = nuevo;
    }

    cout << "\nAlumno registrado con ID: " << nuevo->id
         << " | Costo total: $" << calcularCostoTotal(nuevo)
         << " | Deuda: $" << calcularDeuda(nuevo) << "\n";
}

// Muestra todos los alumnos con cuadernillos y deuda pendiente
void mostrarAlumnos() {
	system("cls");
    cout << "\n======== Registro de alumnos ========\n";
    if (listaAlumnos == NULL) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    Alumno *actual = listaAlumnos;
    while (actual != NULL) {
        cout << "\nID: " << actual->id
             << " | " << actual->nombre
             << " | Plantel: " << actual->plantel
             << " | Grupo: " << actual->grupo << "\n";

        Cuadernillo *c = actual->cuadernillos;
        while (c != NULL) {
            cout << "   - Folio #" << c->folio
                 << " | " << c->materia
                 << " | Cant: " << c->cantidad
                 << " | $" << c->precioUnitario << " c/u"
                 << " | " << (c->maquilado ? "Maquilado" : "Pendiente")
                 << "\n";
            c = c->sig;
        }

        cout << "   Costo total: $" << calcularCostoTotal(actual)
             << " | Abono: $" << actual->abono
             << " | Deuda: $" << calcularDeuda(actual) << "\n";

        actual = actual->sig;
    }
}

// Registra abono a un alumno
void registrarAbono() {
	system("cls");
	cout << "\n======== Registro de abonos ========\n";
    if (listaAlumnos == NULL) {
        cout << "\nNo hay alumnos registrados.\n";
        return;
    }
    int id;
    cout << "\nID del alumno: ";
    cin >> id;

    Alumno *a = buscarAlumno(id);
    if (a == NULL) {
        cout << "No se encontro ese alumno.\n";
        return;
    }

    double monto;
    cout << " El Alumno " << a->nombre << endl;
    cout << " Deuda actual: $" << calcularDeuda(a) << "\n";
    cout << " Monto a abonar: $";
    cin >> monto;
    a->abono += monto;

    cout << "Abono registrado. Nueva deuda: $" << calcularDeuda(a) << "\n";
}

// FUNCIONES - COLA DE PRODUCCION (consultar y maquilar)

// Muestra los cuadernillos pendientes de maquilar
void mostrarColaProduccion() {
	system("cls");
    cout << "\n======== Cuadernillos pendientes de maquilar ========\n";
    if (inicioCola == NULL) {
        cout << "No hay cuadernillos pendientes.\n";
        return;
    }
    NodoCola *actual = inicioCola;
    while (actual != NULL) {
        cout << "Folio #" << actual->cuadernillo->folio
             << " | Alumno: " << actual->alumno->nombre
             << " | Grupo: " << actual->alumno->grupo
             << " | " << actual->cuadernillo->materia
             << " x" << actual->cuadernillo->cantidad << "\n";
        actual = actual->sig;
    }
}

// Inserta un cuadernillo maquilado en el arbol de historial
void insertarHistorial(Alumno *alumno, Cuadernillo *cuadernillo) {
    NodoHistorial *nuevo = new NodoHistorial;
    nuevo->alumno = alumno;
    nuevo->cuadernillo = cuadernillo;
    nuevo->folio = cuadernillo->folio;
    nuevo->izq = NULL;
    nuevo->der = NULL;

    if (raizHistorial == NULL) {
        raizHistorial = nuevo;
        return;
    }

    NodoHistorial *actual = raizHistorial;
    while (true) {
        if (nuevo->folio < actual->folio) {
            if (actual->izq == NULL) { actual->izq = nuevo; return; }
            actual = actual->izq;
        } else {
            if (actual->der == NULL) { actual->der = nuevo; return; }
            actual = actual->der;
        }
    }
}

// Saca el cuadernillo al frente de la cola, lo marca como maquilado y lo manda al arbol de historial
void maquilarSiguiente() {
	system("cls");
	cout << "\n======== Cola de cuadernillos pendientes ========\n";
    if (inicioCola == NULL) {
        cout << "\nNo hay cuadernillos pendientes.\n";
        return;
    }

    NodoCola *nodo = inicioCola;
    inicioCola = inicioCola->sig;
    if (inicioCola == NULL) finCola = NULL;

    nodo->cuadernillo->maquilado = true;

    cout << "\nMaquilando folio #" << nodo->cuadernillo->folio
         << " (" << nodo->cuadernillo->materia << " x"
         << nodo->cuadernillo->cantidad << ") para "
         << nodo->alumno->nombre << " - Grupo " << nodo->alumno->grupo << "\n";

    insertarHistorial(nodo->alumno, nodo->cuadernillo);

    delete nodo;
    cout << "Cuadernillo maquilado y guardado en el historial.\n";
}

// FUNCIONES - ARBOL DE HISTORIAL (busqueda y reportes)

NodoHistorial* buscarEnHistorial(NodoHistorial *nodo, int folio) {
    if (nodo == NULL) return NULL;
    if (nodo->folio == folio) return nodo;
    if (folio < nodo->folio) return buscarEnHistorial(nodo->izq, folio);
    return buscarEnHistorial(nodo->der, folio);
}

void buscarCuadernilloHistorial() {
	system("cls");
	cout << "\n======== Buscar cuadernillos por folio ========\n";
    if (raizHistorial == NULL) {
        cout << "\nEl historial esta vacio.\n";
        return;
    }
    int folio;
    cout << "\nFolio a buscar: ";
    cin >> folio;

    NodoHistorial *r = buscarEnHistorial(raizHistorial, folio);
    if (r == NULL) {
        cout << "No se encontro ese folio en el historial.\n";
    } else {
        cout << "Encontrado -> Folio #" << r->folio
             << " | " << r->alumno->nombre
             << " | Grupo: " << r->alumno->grupo
             << " | " << r->cuadernillo->materia
             << " x" << r->cuadernillo->cantidad << "\n";
    }
}

void mostrarHistorialInOrder(NodoHistorial *nodo) {
    if (nodo == NULL) return;
    mostrarHistorialInOrder(nodo->izq);
    cout << "Folio #" << nodo->folio
         << " | " << nodo->alumno->nombre
         << " | Grupo: " << nodo->alumno->grupo
         << " | " << nodo->cuadernillo->materia
         << " x" << nodo->cuadernillo->cantidad << "\n";
    mostrarHistorialInOrder(nodo->der);
}

void mostrarHistorial() {
	system("cls");
    cout << "\n======== Historial de cuadernillos completados ========\n";
    if (raizHistorial == NULL) {
        cout << "El historial esta vacio.\n";
        return;
    }
    mostrarHistorialInOrder(raizHistorial);
}

// FUNCIONES - REPORTE DE FALTANTES POR GRUPO

void reporteFaltantesGrupo() {
	system("cls");
	cout << "\n======== Reporte faltantes ========\n";
    if (listaAlumnos == NULL) {
        cout << "\nNo hay alumnos registrados.\n";
        return;
    }

    string grupo;
    cin.ignore();
    cout << "\nGrupo a consultar (ej. 3A): ";
    getline(cin, grupo);

    // 1. Cuadernillos pendientes de ese grupo (se recorre la cola)
    int pendientes = 0;
    NodoCola *nodoCola = inicioCola;
    while (nodoCola != NULL) {
        if (nodoCola->alumno->grupo == grupo) pendientes++;
        nodoCola = nodoCola->sig;
    }

    // 2. Deuda total pendiente de cobrar en ese grupo (se recorre la lista)
    double deudaGrupo = 0;
    bool grupoEncontrado = false;
    Alumno *actual = listaAlumnos;
    while (actual != NULL) {
        if (actual->grupo == grupo) {
            grupoEncontrado = true;
            deudaGrupo += calcularDeuda(actual);
        }
        actual = actual->sig;
    }

    if (!grupoEncontrado) {
        cout << "No hay registros para el grupo " << grupo << ".\n";
        return;
    }

    cout << "\n--- Reporte del grupo " << grupo << " ---\n";
    cout << "Cuadernillos pendientes de maquilar: " << pendientes << "\n";
    cout << "Deuda total pendiente de cobrar: $" << deudaGrupo << "\n";
}


void mostrarMenu() {
    cout << "\n   ===========================================================\n";
    cout << "            Sistema de Gestion - El Rincon del Saber\n";
    cout << "   ===========================================================\n\n";
    cout << "     1. Registrar alumno y pedido\n";
    cout << "     2. Mostrar alumnos y sus pedidos\n";
    cout << "     3. Registrar abono\n";
    cout << "     4. Ver cuadernillos pendientes de maquilar\n";
    cout << "     5. Maquilar siguiente cuadernillo\n";
    cout << "     6. Buscar cuadernillo en historial (por folio)\n";
    cout << "     7. Mostrar historial completo\n";
    cout << "     8. Reporte de faltantes por grupo\n";
    cout << "     9. Salir\n\n";
    cout << "\n   ===========================================================\n\n";
    cout << " Seleccione una Opcion: ";
}

int main() {
	system("mode con: cols=65 lines=25");
	system("title  El Rincon del Saber V1.0");
    int opcion;

    do {
        system("cls");
        mostrarMenu();
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " Opcion invalida, intenta de nuevo.\n";
            system("pause");
            continue;
        }

        switch (opcion) {
            case 1: registrarAlumno();
			break;
            case 2: mostrarAlumnos();
			break;
            case 3: registrarAbono();
			break;
            case 4: mostrarColaProduccion(); 
			break;
            case 5: maquilarSiguiente(); 
			break;
            case 6: buscarCuadernilloHistorial(); 
			break;
            case 7: mostrarHistorial(); 
			break;
            case 8: reporteFaltantesGrupo(); 
			break;
            case 9:{
            system("cls");
            cout <<"\n   ===========================================================";
			cout << "\n\n\n                     Saliendo del sistema... \n\n                Gracias por Elegir Evansoft inc.\n\n\n";
			cout <<"   ===========================================================\n\n\n";			 
			break;
		    }
            default: 
			cout << "\nOpcion no valida.\n";
        }
        system("pause");

    } while (opcion != 9);

    return 0;
}
