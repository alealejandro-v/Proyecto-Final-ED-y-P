// Implementación de las utilidades de dibujo (ver Ui.h)
#include "Ui.h"

namespace Ui {

sf::Color colorFondo()  { return sf::Color(30, 34, 52); }
sf::Color colorPanel()  { return sf::Color(45, 51, 78); }
sf::Color colorFicha()  { return sf::Color(86, 128, 233); }
sf::Color colorAcento() { return sf::Color(255, 200, 60); }
sf::Color colorTexto()  { return sf::Color(235, 238, 250); }

void dibujarTexto(sf::RenderTarget& destino, const sf::Font& fuente, const std::string& texto,
                  float x, float y, unsigned tamano, sf::Color color, bool centrado) {
#ifdef SFML_V3
    sf::Text t(fuente, sf::String::fromUtf8(texto.begin(), texto.end()), tamano);
#else
    sf::Text t;
    t.setFont(fuente);
    t.setString(sf::String::fromUtf8(texto.begin(), texto.end()));
    t.setCharacterSize(tamano);
#endif
    t.setFillColor(color);
    if (centrado) {
        sf::FloatRect b = t.getLocalBounds();
#ifdef SFML_V3
        t.setOrigin(sf::Vector2f(b.position.x + b.size.x / 2.f, 0.f));
#else
        t.setOrigin(b.left + b.width / 2.f, 0.f);
#endif
    }
    t.setPosition(sf::Vector2f(x, y));
    destino.draw(t);
}

void dibujarBoton(sf::RenderTarget& destino, const sf::Font& fuente, const Boton& boton,
                  float mouseX, float mouseY) {
    sf::RectangleShape rect(sf::Vector2f(boton.area.width, boton.area.height));
    rect.setPosition(sf::Vector2f(boton.area.left, boton.area.top));
    bool encima = boton.contiene(mouseX, mouseY);
    if (!boton.habilitado) rect.setFillColor(sf::Color(70, 74, 92));
    else rect.setFillColor(encima ? sf::Color(110, 150, 250) : colorFicha());
    rect.setOutlineThickness(2.f);
    rect.setOutlineColor(sf::Color(20, 24, 40));
    destino.draw(rect);
    sf::Color texto = boton.habilitado ? sf::Color::White : sf::Color(140, 144, 160);
    dibujarTexto(destino, fuente, boton.texto, boton.area.left + boton.area.width / 2.f,
                 boton.area.top + boton.area.height / 2.f - 12.f, 20, texto, true);
}

void dibujarTablero(sf::RenderTarget& destino, const sf::Font& fuente, const Tablero& tablero,
                    float x, float y, float celda, int resaltada, int seleccionada) {
    sf::RectangleShape marco(sf::Vector2f(celda * Tablero::LADO + 12.f, celda * Tablero::LADO + 12.f));
    marco.setPosition(sf::Vector2f(x - 6.f, y - 6.f));
    marco.setFillColor(sf::Color(18, 20, 32));
    destino.draw(marco);

    for (int i = 0; i < Tablero::TOTAL; ++i) {
        float cx = x + (i % Tablero::LADO) * celda;
        float cy = y + (i / Tablero::LADO) * celda;
        int valor = tablero.obtener(i);
        if (valor == 0 && i != resaltada && i != seleccionada) continue;   // Espacio libre
        sf::RectangleShape ficha(sf::Vector2f(celda - 6.f, celda - 6.f));
        ficha.setPosition(sf::Vector2f(cx + 3.f, cy + 3.f));
        ficha.setFillColor(valor == 0 ? sf::Color(40, 44, 66) : colorFicha());
        if (i == resaltada) { ficha.setOutlineThickness(4.f); ficha.setOutlineColor(colorAcento()); }
        else if (i == seleccionada) { ficha.setOutlineThickness(4.f); ficha.setOutlineColor(sf::Color(120, 255, 180)); }
        destino.draw(ficha);
        if (valor != 0)
            dibujarTexto(destino, fuente, std::to_string(valor), cx + celda / 2.f,
                         cy + celda / 2.f - celda * 0.32f, static_cast<unsigned>(celda * 0.55f),
                         sf::Color::White, true);
    }
}

int celdaEn(float px, float py, float x, float y, float celda) {
    if (px < x || py < y) return -1;
    int col = static_cast<int>((px - x) / celda), fila = static_cast<int>((py - y) / celda);
    if (col >= Tablero::LADO || fila >= Tablero::LADO) return -1;
    return fila * Tablero::LADO + col;
}

}
