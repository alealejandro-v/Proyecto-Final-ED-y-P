// Jerarquía de heurísticas para A*. "Heuristica" es abstracta; las clases
// derivadas implementan calcular() (POLIMORFISMO).

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include "Tablero.h"
#include <cstdlib>
#include <string>

// Clase base abstracta: estima el costo restante de un estado hacia la meta.
class Heuristica {
public:
    virtual ~Heuristica() {}
    virtual int calcular(const Tablero& estado, const Tablero& meta) const = 0;
    virtual std::string nombre() const = 0;
};

// Distancia de Manhattan: suma de |Δfila| + |Δcolumna| de cada ficha (sin el vacío).
// Es admisible y consistente, por lo que A* devuelve soluciones óptimas.
class HeuristicaManhattan : public Heuristica {
public:
    int calcular(const Tablero& estado, const Tablero& meta) const override {
        int total = 0;
        for (int i = 0; i < Tablero::TOTAL; ++i) {
            int ficha = estado.obtener(i);
            if (ficha == 0) continue;
            int destino = meta.posicionDe(ficha);
            total += std::abs(i / Tablero::LADO - destino / Tablero::LADO)
                   + std::abs(i % Tablero::LADO - destino % Tablero::LADO);
        }
        return total;
    }
    std::string nombre() const override { return "Distancia Manhattan"; }
};

// Piezas mal colocadas (Hamming): cuenta las fichas que no están en su meta.
class HeuristicaHamming : public Heuristica {
public:
    int calcular(const Tablero& estado, const Tablero& meta) const override {
        int total = 0;
        for (int i = 0; i < Tablero::TOTAL; ++i)
            if (estado.obtener(i) != 0 && estado.obtener(i) != meta.obtener(i)) ++total;
        return total;
    }
    std::string nombre() const override { return "Piezas mal colocadas"; }
};

#endif
