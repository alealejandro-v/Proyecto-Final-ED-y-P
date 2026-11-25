// =============================================================================
// Pantalla.h
// Clase base abstracta de todas las pantallas del juego (POLIMORFISMO): el bucle
// principal solo conoce "Pantalla" y llama a sus métodos virtuales.
// =============================================================================
#ifndef PANTALLA_H
#define PANTALLA_H

#include <SFML/Graphics.hpp>
#include "Compat.h"

class Juego;   // Declaración adelantada

class Pantalla {
protected:
    Juego& juego;   // Acceso a recursos, puntajes y cambio de pantalla

public:
    explicit Pantalla(Juego& j) : juego(j) {}
    virtual ~Pantalla() {}
    virtual void manejarEvento(const sf::Event& evento) = 0;   // Teclado / ratón
    virtual void actualizar() {}                               // Lógica por cuadro
    virtual void dibujar(sf::RenderWindow& ventana) = 0;       // Dibujo
};

#endif
