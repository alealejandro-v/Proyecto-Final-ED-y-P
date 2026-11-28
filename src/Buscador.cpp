#include "Buscador.h"
#include "Estructuras.h"
#include <unordered_map>

namespace {
    // Nodo del árbol de búsqueda: guarda el estado y el enlace a su padre.
    struct NodoBusqueda {
        Tablero estado;
        int g;          // Costo real desde el inicio (profundidad)
        int h;          // Heurística hacia la meta
        int padre;      // Índice del nodo padre en el árbol (-1 en la raíz)
        int pieza;      // Celda de la ficha movida (en el estado del padre)
    };

    // Orden de la cola de prioridad: menor f = g + h; en empate, menor h.
    struct ComparadorF {
        const std::vector<NodoBusqueda>* arbol;
        bool operator()(int a, int b) const {
            const NodoBusqueda& x = (*arbol)[a];
            const NodoBusqueda& y = (*arbol)[b];
            int fx = x.g + x.h, fy = y.g + y.h;
            if (fx != fy) return fx < fy;
            return x.h < y.h;
        }
    };

    // Reconstruye el camino inicio -> nodo "indice" recorriendo los padres.
    // Se usa una Pila para invertir el orden (hoja -> raíz) a (raíz -> hoja).
    void reconstruir(const std::vector<NodoBusqueda>& arbol, int indice, ResultadoBusqueda& r) {
        Pila<int> pila;
        for (int i = indice; i != -1; i = arbol[i].padre) pila.apilar(i);
        r.camino.clear();
        r.piezas.clear();
        while (!pila.estaVacia()) {
            int i = pila.desapilar();
            r.camino.push_back(arbol[i].estado);
            if (arbol[i].padre != -1) r.piezas.push_back(arbol[i].pieza);
        }
    }
}

BuscadorAEstrella::BuscadorAEstrella(const Heuristica& h, int altura, int nodos)
    : heuristica(h), alturaMaxima(altura), nodosMaximos(nodos) {}

ResultadoBusqueda BuscadorAEstrella::buscar(const Tablero& inicio, const Tablero& meta) {
    ResultadoBusqueda r;
    r.camino.push_back(inicio);
    if (!Tablero::sonConectables(inicio, meta)) { r.sinSolucion = true; return r; }

    std::vector<NodoBusqueda> arbol;
    std::unordered_map<uint32_t, int> mejorG;   // Mejor g conocido por estado
    ComparadorF comparador{&arbol};
    MonticuloMin<int, ComparadorF> abierta(comparador);

    arbol.push_back({inicio, 0, heuristica.calcular(inicio, meta), -1, -1});
    mejorG[inicio.clave()] = 0;
    abierta.insertar(0);

    while (!abierta.estaVacio()) {
        int indice = abierta.extraerMinimo();
        NodoBusqueda actual = arbol[indice];          // Copia: el vector puede crecer
        if (actual.g > mejorG[actual.estado.clave()]) continue;   // Entrada obsoleta

        if (actual.estado == meta) {                  // ¡Meta alcanzada!
            r.resuelto = true;
            reconstruir(arbol, indice, r);
            r.nodosGenerados = static_cast<int>(arbol.size());
            return r;
        }
        ++r.nodosExpandidos;
        if (alturaMaxima > 0 && actual.g >= alturaMaxima) continue;   // Árbol acotado
        if (nodosMaximos > 0 && static_cast<int>(arbol.size()) >= nodosMaximos) break;

        // Expansión: un sucesor por cada movimiento legal
        for (int pieza : actual.estado.movimientosLegales()) {
            Tablero hijo = actual.estado;
            hijo.mover(pieza);
            int g = actual.g + 1;
            auto it = mejorG.find(hijo.clave());
            if (it != mejorG.end() && it->second <= g) continue;     // Ya hay mejor camino
            mejorG[hijo.clave()] = g;
            arbol.push_back({hijo, g, heuristica.calcular(hijo, meta), indice, pieza});
            abierta.insertar(static_cast<int>(arbol.size()) - 1);
        }
    }

    // Meta no alcanzada dentro del límite: tomar el nodo más cercano a la meta
    // (menor h; en empate menor g) y devolver el camino hacia él.
    int mejor = -1;
    for (int i = 1; i < static_cast<int>(arbol.size()); ++i) {
        if (mejor == -1 || arbol[i].h < arbol[mejor].h ||
            (arbol[i].h == arbol[mejor].h && arbol[i].g < arbol[mejor].g))
            mejor = i;
    }
    if (mejor != -1) reconstruir(arbol, mejor, r);
    r.nodosGenerados = static_cast<int>(arbol.size());
    return r;
}

ResultadoBusqueda BuscadorAnchura::buscar(const Tablero& inicio, const Tablero& meta) {
    ResultadoBusqueda r;
    r.camino.push_back(inicio);
    if (!Tablero::sonConectables(inicio, meta)) { r.sinSolucion = true; return r; }

    std::vector<NodoBusqueda> arbol;
    std::unordered_map<uint32_t, bool> visitado;
    Cola<int> frontera;
    arbol.push_back({inicio, 0, 0, -1, -1});
    visitado[inicio.clave()] = true;
    frontera.encolar(0);

    while (!frontera.estaVacia()) {
        int indice = frontera.desencolar();
        NodoBusqueda actual = arbol[indice];
        if (actual.estado == meta) {
            r.resuelto = true;
            reconstruir(arbol, indice, r);
            r.nodosGenerados = static_cast<int>(arbol.size());
            return r;
        }
        ++r.nodosExpandidos;
        for (int pieza : actual.estado.movimientosLegales()) {
            Tablero hijo = actual.estado;
            hijo.mover(pieza);
            if (visitado[hijo.clave()]) continue;
            visitado[hijo.clave()] = true;
            arbol.push_back({hijo, actual.g + 1, 0, indice, pieza});
            frontera.encolar(static_cast<int>(arbol.size()) - 1);
        }
    }
    r.nodosGenerados = static_cast<int>(arbol.size());
    return r;
}
