// =============================================================================
// Recursos.h
// Carga y reproducción de la fuente, los efectos de sonido y la música.
// =============================================================================
#ifndef RECURSOS_H
#define RECURSOS_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <array>
#include <memory>
#include "Compat.h"
#include <string>

enum class Efecto { Clic = 0, Error, Pista, Victoria };

class Recursos {
private:
    sf::Font letra;
    std::array<sf::SoundBuffer, 4> buffers;
    std::array<std::unique_ptr<sf::Sound>, 4> sonidos;   // Se crean tras cargar su buffer
    sf::Music musica;
    bool sonidoActivo;
    bool audioCargado;

public:
    Recursos();
    // Busca la carpeta assets en el directorio actual o en los superiores.
    // Devuelve false si no se encontró la fuente (el juego no puede iniciar).
    bool cargar();
    const sf::Font& fuente() const { return letra; }
    void reproducir(Efecto efecto);        // Reproduce un efecto si el sonido está activo
    void alternarSonido();                 // Activa / silencia efectos y música
    bool sonidoEstaActivo() const { return sonidoActivo; }
};

#endif
