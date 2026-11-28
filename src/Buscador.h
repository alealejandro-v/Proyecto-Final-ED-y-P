// Jerarquía de algoritmos de búsqueda sobre el 8-puzzle.
//   Buscador (abstracta) -> BuscadorAEstrella  (A* con heurística + árbol acotado)
//                        -> BuscadorAnchura    (BFS con Cola; sirve para verificar A*)
#ifndef BUSCADOR_H
#define BUSCADOR_H

#include "Tablero.h"
#include "Heuristica.h"
#include <vector>

// Resultado de una búsqueda.
struct ResultadoBusqueda {
    bool resuelto = false;          // true si el camino termina en la meta
    bool sinSolucion = false;       // true si inicio y meta no son conectables
    std::vector<Tablero> camino;    // Estados desde el inicio (incluido) hasta el final del camino
    std::vector<int> piezas;        // piezas[i] = celda de la ficha que se mueve en el paso i
    int nodosGenerados = 0;         // Tamaño del árbol construido
    int nodosExpandidos = 0;        // Nodos sacados de la cola de prioridad y expandidos
    int pasos() const { return camino.empty() ? 0 : static_cast<int>(camino.size()) - 1; }
};

// Interfaz común de los buscadores (POLIMORFISMO).
class Buscador {
public:
    virtual ~Buscador() {}
    virtual ResultadoBusqueda buscar(const Tablero& inicio, const Tablero& meta) = 0;
};

// A*: f(n) = g(n) + h(n). La cola de prioridad es un montículo mínimo.
class BuscadorAEstrella : public Buscador {
private:
    const Heuristica& heuristica;   // Heurística usada (inyectada, polimórfica)
    int alturaMaxima;               // Altura máxima del árbol (0 = sin límite)
    int nodosMaximos;               // Tope de nodos generados (0 = sin límite)

public:
    // Si el árbol se acota y la meta no se alcanza, el resultado es el camino
    // hacia el nodo alcanzable más cercano a la solución (menor h).
    BuscadorAEstrella(const Heuristica& h, int alturaMaxima = 0, int nodosMaximos = 0);
    ResultadoBusqueda buscar(const Tablero& inicio, const Tablero& meta) override;
};

// Búsqueda en anchura: siempre óptima; usada como referencia en las pruebas.
class BuscadorAnchura : public Buscador {
public:
    ResultadoBusqueda buscar(const Tablero& inicio, const Tablero& meta) override;
};

#endif
