// =============================================================================
// Estructuras.h
// Estructuras de datos propias (plantillas) usadas por el proyecto:
//   - Pila        : LIFO con nodos enlazados (reconstruir caminos, deshacer).
//   - Cola        : FIFO con nodos enlazados (búsqueda en anchura).
//   - MonticuloMin: montículo binario (cola de prioridad de A*).
// =============================================================================
#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <vector>
#include <utility>

// ---------------------------------------------------------------------------
// Pila (LIFO) implementada con lista simplemente enlazada.
// ---------------------------------------------------------------------------
template <typename T>
class Pila {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo(const T& d, Nodo* s) : dato(d), siguiente(s) {}
    };
    Nodo* tope;      // Nodo superior de la pila
    int cantidad;    // Número de elementos almacenados

public:
    Pila() : tope(nullptr), cantidad(0) {}
    Pila(const Pila&) = delete;             // Evita copias superficiales
    Pila& operator=(const Pila&) = delete;
    ~Pila() { vaciar(); }

    // Inserta un elemento en el tope.
    void apilar(const T& dato) { tope = new Nodo(dato, tope); ++cantidad; }

    // Extrae y devuelve el elemento del tope (la pila no debe estar vacía).
    T desapilar() {
        Nodo* viejo = tope;
        T dato = viejo->dato;
        tope = viejo->siguiente;
        delete viejo;
        --cantidad;
        return dato;
    }

    const T& verTope() const { return tope->dato; }
    bool estaVacia() const { return tope == nullptr; }
    int tamano() const { return cantidad; }

    // Elimina todos los elementos.
    void vaciar() { while (!estaVacia()) desapilar(); }
};

// ---------------------------------------------------------------------------
// Cola (FIFO) implementada con lista enlazada con puntero al final.
// ---------------------------------------------------------------------------
template <typename T>
class Cola {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        explicit Nodo(const T& d) : dato(d), siguiente(nullptr) {}
    };
    Nodo* frente;
    Nodo* final;
    int cantidad;

public:
    Cola() : frente(nullptr), final(nullptr), cantidad(0) {}
    Cola(const Cola&) = delete;
    Cola& operator=(const Cola&) = delete;
    ~Cola() { vaciar(); }

    // Agrega un elemento al final de la cola.
    void encolar(const T& dato) {
        Nodo* nuevo = new Nodo(dato);
        if (final) final->siguiente = nuevo; else frente = nuevo;
        final = nuevo;
        ++cantidad;
    }

    // Extrae y devuelve el elemento del frente (la cola no debe estar vacía).
    T desencolar() {
        Nodo* viejo = frente;
        T dato = viejo->dato;
        frente = viejo->siguiente;
        if (!frente) final = nullptr;
        delete viejo;
        --cantidad;
        return dato;
    }

    bool estaVacia() const { return frente == nullptr; }
    int tamano() const { return cantidad; }
    void vaciar() { while (!estaVacia()) desencolar(); }
};

// ---------------------------------------------------------------------------
// Montículo mínimo (cola de prioridad). El comparador recibe (a, b) y debe
// devolver true si "a" tiene MAYOR prioridad (es menor) que "b".
// ---------------------------------------------------------------------------
template <typename T, typename Comparador>
class MonticuloMin {
private:
    std::vector<T> datos;
    Comparador antes;

    // Sube el elemento en la posición i hasta restaurar la propiedad del montículo.
    void subir(int i) {
        while (i > 0) {
            int padre = (i - 1) / 2;
            if (!antes(datos[i], datos[padre])) break;
            std::swap(datos[i], datos[padre]);
            i = padre;
        }
    }

    // Baja el elemento en la posición i hasta restaurar la propiedad del montículo.
    void bajar(int i) {
        int n = static_cast<int>(datos.size());
        while (true) {
            int izq = 2 * i + 1, der = 2 * i + 2, menor = i;
            if (izq < n && antes(datos[izq], datos[menor])) menor = izq;
            if (der < n && antes(datos[der], datos[menor])) menor = der;
            if (menor == i) break;
            std::swap(datos[i], datos[menor]);
            i = menor;
        }
    }

public:
    explicit MonticuloMin(Comparador c) : antes(c) {}

    void insertar(const T& dato) { datos.push_back(dato); subir(static_cast<int>(datos.size()) - 1); }

    // Extrae el elemento de mayor prioridad (el montículo no debe estar vacío).
    T extraerMinimo() {
        T minimo = datos.front();
        datos.front() = datos.back();
        datos.pop_back();
        if (!datos.empty()) bajar(0);
        return minimo;
    }

    bool estaVacio() const { return datos.empty(); }
    int tamano() const { return static_cast<int>(datos.size()); }
};

#endif
