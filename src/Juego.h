#ifndef JUEGO_H
#define JUEGO_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Pantalla.h"
#include "Recursos.h"
#include "GestorPuntajes.h"

class Juego {
private:
    sf::RenderWindow ventana;
    Recursos recursos;
    GestorPuntajes puntajes;
    std::string alias;                       // Jugador actual (vacío = sin identificar)
    std::unique_ptr<Pantalla> actual;        // Pantalla en ejecución
    std::unique_ptr<Pantalla> pendiente;     // Pantalla a activar al final del cuadro
    bool cerrar;

public:
    Juego();
    int ejecutar();                                   // Bucle principal
    void irA(std::unique_ptr<Pantalla> pantalla);     // Cambio diferido de pantalla
    void salir() { cerrar = true; }

    Recursos& obtenerRecursos() { return recursos; }
    GestorPuntajes& obtenerPuntajes() { return puntajes; }
    const std::string& obtenerAlias() const { return alias; }
    void establecerAlias(const std::string& nuevo) { alias = nuevo; }
};

#endif
