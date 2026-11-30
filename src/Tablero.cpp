
#include "Tablero.h"
#include <algorithm>
#include <random>
#include <cstdlib>

namespace {
    // Generador pseudoaleatorio único del módulo (estático local, no global).
    std::mt19937& generador() {
        static std::mt19937 gen(std::random_device{}());
        return gen;
    }
}

Tablero::Tablero() {
    for (int i = 0; i < TOTAL - 1; ++i) celdas[i] = i + 1;
    celdas[TOTAL - 1] = 0;
}

Tablero::Tablero(const std::array<int, TOTAL>& c) : celdas(c) {}

int Tablero::posicionVacio() const { return posicionDe(0); }

int Tablero::posicionDe(int valor) const {
    for (int i = 0; i < TOTAL; ++i) if (celdas[i] == valor) return i;
    return -1;
}

bool Tablero::sonAdyacentes(int a, int b) {
    int fa = a / LADO, ca = a % LADO, fb = b / LADO, cb = b % LADO;
    return std::abs(fa - fb) + std::abs(ca - cb) == 1;
}

bool Tablero::puedeMover(int indice) const {
    if (indice < 0 || indice >= TOTAL || celdas[indice] == 0) return false;
    return sonAdyacentes(indice, posicionVacio());
}

bool Tablero::mover(int indice) {
    if (!puedeMover(indice)) return false;
    std::swap(celdas[indice], celdas[posicionVacio()]);
    return true;
}

void Tablero::intercambiar(int a, int b) {
    if (a < 0 || b < 0 || a >= TOTAL || b >= TOTAL) return;
    std::swap(celdas[a], celdas[b]);
}

std::vector<int> Tablero::movimientosLegales() const {
    std::vector<int> legales;
    int vacio = posicionVacio();
    for (int i = 0; i < TOTAL; ++i)
        if (i != vacio && sonAdyacentes(i, vacio)) legales.push_back(i);
    return legales;
}

bool Tablero::esValido() const {
    bool visto[TOTAL] = {false};
    for (int v : celdas) {
        if (v < 0 || v >= TOTAL || visto[v]) return false;
        visto[v] = true;
    }
    return true;
}

int Tablero::inversiones() const {
    int cuenta = 0;
    for (int i = 0; i < TOTAL; ++i)
        for (int j = i + 1; j < TOTAL; ++j)
            if (celdas[i] && celdas[j] && celdas[i] > celdas[j]) ++cuenta;
    return cuenta;
}

bool Tablero::sonConectables(const Tablero& a, const Tablero& b) {
    return (a.inversiones() % 2) == (b.inversiones() % 2);
}

uint32_t Tablero::clave() const {
    uint32_t k = 0;
    for (int v : celdas) k = k * 9 + static_cast<uint32_t>(v);
    return k;
}

std::string Tablero::aTexto() const {
    std::string s;
    for (int i = 0; i < TOTAL; ++i) {
        s += (celdas[i] == 0 ? '_' : static_cast<char>('0' + celdas[i]));
        s += (i % LADO == LADO - 1) ? '\n' : ' ';
    }
    return s;
}

Tablero Tablero::aleatorioPorPasos(const Tablero& meta, int pasos) {
    Tablero t = meta;
    int anterior = -1;                       // Evita deshacer el movimiento previo
    do {
        for (int i = 0; i < pasos; ++i) {
            std::vector<int> legales = t.movimientosLegales();
            int vacio = t.posicionVacio();
            // Quitar la ficha que acaba de ocupar el vacío anterior (retroceso)
            legales.erase(std::remove(legales.begin(), legales.end(), anterior), legales.end());
            int elegido = legales[generador()() % legales.size()];
            anterior = vacio;
            t.mover(elegido);
        }
    } while (t == meta);                     // Garantiza un tablero distinto a la meta
    return t;
}

Tablero Tablero::aleatorioResoluble(const Tablero& meta) {
    std::array<int, TOTAL> c = meta.celdas;
    Tablero t(c);
    do {
        std::shuffle(c.begin(), c.end(), generador());
        t = Tablero(c);
    } while (t == meta || !sonConectables(t, meta));
    return t;
}
