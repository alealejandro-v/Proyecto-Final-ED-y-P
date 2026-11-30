
#ifndef NIVEL_H
#define NIVEL_H

#include "Tablero.h"
#include <string>
#include <algorithm>

class Nivel {
public:
    virtual ~Nivel() {}
    virtual std::string nombre() const = 0;
    virtual std::string descripcion() const = 0;
    // Genera el estado inicial de una partida.
    virtual Tablero generarInicio(const Tablero& meta) const = 0;
    // Límite de movimientos (0 = sin límite) dado el número óptimo de movimientos.
    virtual int limiteMovimientos(int movimientosOptimos) const = 0;
    // Pistas permitidas por partida (-1 = ilimitadas).
    virtual int pistasPermitidas() const = 0;
    // Puntos obtenidos al ganar.
    virtual long calcularPuntos(int movimientos, int segundos, int pistas) const = 0;
};

// Nivel 1: ejercicio libre, mezcla suave, sin límite de movimientos, pistas ilimitadas.
class NivelClasico : public Nivel {
public:
    std::string nombre() const override { return "Nivel 1 - Clasico"; }
    std::string descripcion() const override {
        return "Mezcla suave. Sin limite de movimientos.\nPistas ilimitadas (-30 pts cada una).";
    }
    Tablero generarInicio(const Tablero& meta) const override {
        return Tablero::aleatorioPorPasos(meta, 22);
    }
    int limiteMovimientos(int) const override { return 0; }
    int pistasPermitidas() const override { return -1; }
    long calcularPuntos(int movimientos, int segundos, int pistas) const override {
        return std::max(100L, 1000L - 5L * movimientos - segundos - 30L * pistas);
    }
};

// Nivel 2: mezcla totalmente aleatoria, limite de movimientos y solo 3 pistas.
class NivelReto : public Nivel {
public:
    std::string nombre() const override { return "Nivel 2 - Reto"; }
    std::string descripcion() const override {
        return "Mezcla aleatoria total. Limite: optimo + 20 mov.\nMaximo 3 pistas (-100 pts cada una).";
    }
    Tablero generarInicio(const Tablero& meta) const override {
        return Tablero::aleatorioResoluble(meta);
    }
    int limiteMovimientos(int movimientosOptimos) const override { return movimientosOptimos + 20; }
    int pistasPermitidas() const override { return 3; }
    long calcularPuntos(int movimientos, int segundos, int pistas) const override {
        return std::max(300L, 3000L - 15L * movimientos - 2L * segundos - 100L * pistas);
    }
};

#endif
