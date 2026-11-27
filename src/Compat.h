// =============================================================================
// Compat.h
// Capa de compatibilidad entre SFML 2.x y SFML 3.x (la API de eventos, texto y
// ventanas cambió). El resto del programa usa solo estas funciones para eventos.
// =============================================================================
#ifndef COMPAT_H
#define COMPAT_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

#if SFML_VERSION_MAJOR >= 3
    #define SFML_V3 1
#endif

// Teclas que usa el juego.
enum class Tecla { Escape, Retorno, U, H, N, Otra };

// ¿El evento es un clic izquierdo? Devuelve la posición en (x, y).
inline bool esClicIzquierdo(const sf::Event& e, float& x, float& y) {
#ifdef SFML_V3
    if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
        if (m->button != sf::Mouse::Button::Left) return false;
        x = static_cast<float>(m->position.x);
        y = static_cast<float>(m->position.y);
        return true;
    }
    return false;
#else
    if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
        x = static_cast<float>(e.mouseButton.x);
        y = static_cast<float>(e.mouseButton.y);
        return true;
    }
    return false;
#endif
}

// ¿El evento es una tecla presionada? Devuelve cuál en "tecla".
inline bool esTecla(const sf::Event& e, Tecla& tecla) {
#ifdef SFML_V3
    const auto* k = e.getIf<sf::Event::KeyPressed>();
    if (!k) return false;
    switch (k->code) {
        case sf::Keyboard::Key::Escape: tecla = Tecla::Escape; break;
        case sf::Keyboard::Key::Enter:  tecla = Tecla::Retorno; break;
        case sf::Keyboard::Key::U:      tecla = Tecla::U; break;
        case sf::Keyboard::Key::H:      tecla = Tecla::H; break;
        case sf::Keyboard::Key::N:      tecla = Tecla::N; break;
        default:                        tecla = Tecla::Otra; break;
    }
    return true;
#else
    if (e.type != sf::Event::KeyPressed) return false;
    switch (e.key.code) {
        case sf::Keyboard::Escape: tecla = Tecla::Escape; break;
        case sf::Keyboard::Return: tecla = Tecla::Retorno; break;
        case sf::Keyboard::U:      tecla = Tecla::U; break;
        case sf::Keyboard::H:      tecla = Tecla::H; break;
        case sf::Keyboard::N:      tecla = Tecla::N; break;
        default:                   tecla = Tecla::Otra; break;
    }
    return true;
#endif
}

// ¿El evento es texto escrito? Devuelve el código Unicode.
inline bool esTexto(const sf::Event& e, unsigned& codigo) {
#ifdef SFML_V3
    if (const auto* t = e.getIf<sf::Event::TextEntered>()) { codigo = static_cast<unsigned>(t->unicode); return true; }
    return false;
#else
    if (e.type == sf::Event::TextEntered) { codigo = e.text.unicode; return true; }
    return false;
#endif
}

// ¿El evento es el cierre de la ventana?
inline bool esCierre(const sf::Event& e) {
#ifdef SFML_V3
    return e.is<sf::Event::Closed>();
#else
    return e.type == sf::Event::Closed;
#endif
}

inline sf::VideoMode modoVideo(unsigned ancho, unsigned alto) {
#ifdef SFML_V3
    return sf::VideoMode({ancho, alto});
#else
    return sf::VideoMode(ancho, alto);
#endif
}

#endif
