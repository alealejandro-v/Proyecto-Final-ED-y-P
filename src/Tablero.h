
#ifndef TABLERO_H
#define TABLERO_H

#include <array>
#include <string>
#include <vector>
#include <cstdint>

class Tablero {
public:
    static const int LADO = 3;
    static const int TOTAL = 9;

private:
    std::array<int, TOTAL> celdas;   // Valor de cada celda (0 = vacío)

public:
    Tablero();                                         // Configuración meta clásica
    explicit Tablero(const std::array<int, TOTAL>& c); // Configuración arbitraria

    int obtener(int indice) const { return celdas[indice]; }
    int posicionVacio() const;                 // Índice de la celda vacía
    int posicionDe(int valor) const;           // Índice donde está una ficha
    static bool sonAdyacentes(int a, int b);   // ¿Celdas a y b comparten lado?
    bool puedeMover(int indice) const;         // ¿La ficha en "indice" toca el vacío?
    bool mover(int indice);                    // Mueve la ficha al vacío (true si fue legal)
    void intercambiar(int a, int b);           // Intercambia dos celdas (edición libre)
    std::vector<int> movimientosLegales() const; // Celdas de fichas que pueden moverse

    bool esValido() const;                     // ¿Es una permutación de 0..8?
    int inversiones() const;                   // Inversiones (sin contar el vacío)
    // Dos estados son conectables (uno se resuelve al otro) si tienen la misma
    // paridad de inversiones (para tableros de ancho impar).
    static bool sonConectables(const Tablero& a, const Tablero& b);

    uint32_t clave() const;                    // Entero único del estado (para hashing)
    std::string aTexto() const;                // Representación en texto (depuración)

    bool operator==(const Tablero& o) const { return celdas == o.celdas; }
    bool operator!=(const Tablero& o) const { return !(*this == o); }

    // Genera un estado inicial aleatorio mediante "pasos" movimientos desde la meta.
    static Tablero aleatorioPorPasos(const Tablero& meta, int pasos);
    // Genera una permutación aleatoria que SÍ puede resolverse hacia la meta.
    static Tablero aleatorioResoluble(const Tablero& meta);
};

#endif
