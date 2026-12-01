// =============================================================================
// Ui.h
// Utilidades de dibujo reutilizables: texto, botones y tablero.
// =============================================================================
#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include "Compat.h"
#include <string>
#include "Tablero.h"

namespace Ui {
    // Paleta de colores del juego.
    sf::Color colorFondo();
    sf::Color colorPanel();
    sf::Color colorFicha();
    sf::Color colorAcento();
    sf::Color colorTexto();

    // Botón rectangular con texto.
    struct Boton {
        struct Area { float left, top, width, height; } area;   // Rectángulo del botón
        std::string texto;
        bool habilitado = true;
        Boton() : area{0, 0, 0, 0} {}
        Boton(float x, float y, float ancho, float alto, const std::string& t)
            : area{x, y, ancho, alto}, texto(t) {}
        bool contiene(float px, float py) const {
            return habilitado && px >= area.left && px < area.left + area.width &&
                   py >= area.top && py < area.top + area.height;
        }
    };

    // Dibuja texto UTF-8; si centrado es true, "x" es el centro horizontal.
    void dibujarTexto(sf::RenderTarget& destino, const sf::Font& fuente, const std::string& texto,
                      float x, float y, unsigned tamano, sf::Color color, bool centrado = false);
    void dibujarBoton(sf::RenderTarget& destino, const sf::Font& fuente, const Boton& boton,
                      float mouseX, float mouseY);
    // Dibuja un tablero 3x3 con esquina (x,y). "resaltada" (borde amarillo) y
    // "seleccionada" (borde azul) son índices de celda o -1.
    void dibujarTablero(sf::RenderTarget& destino, const sf::Font& fuente, const Tablero& tablero,
                        float x, float y, float celda, int resaltada = -1, int seleccionada = -1);
    // Devuelve la celda (0..8) bajo el punto (px,py) o -1 si está fuera del tablero.
    int celdaEn(float px, float py, float x, float y, float celda);
}

#endif
