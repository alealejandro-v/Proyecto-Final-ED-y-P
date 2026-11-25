// Implementación de Recursos (ver Recursos.h)
#include "Recursos.h"
#include <iostream>
#include <fstream>

Recursos::Recursos() : sonidoActivo(true), audioCargado(false) {}

bool Recursos::cargar() {
    const char* candidatas[] = {"assets/", "../assets/", "../../assets/", "../../../assets/"};
    std::string carpeta;
    for (const char* c : candidatas) {
        std::ifstream prueba(std::string(c) + "fuente.ttf");
        if (prueba) { carpeta = c; break; }
    }
#ifdef SFML_V3
    bool fuenteOk = !carpeta.empty() && letra.openFromFile(carpeta + "fuente.ttf");
#else
    bool fuenteOk = !carpeta.empty() && letra.loadFromFile(carpeta + "fuente.ttf");
#endif
    if (!fuenteOk) {
        std::cerr << "No se encontro la carpeta assets/ (fuente.ttf).\n";
        return false;
    }
    // El audio es opcional: si falta un archivo el juego continúa sin ese sonido.
    const char* nombres[] = {"clic.wav", "error.wav", "pista.wav", "victoria.wav"};
    audioCargado = true;
    for (size_t i = 0; i < buffers.size(); ++i) {
        if (buffers[i].loadFromFile(carpeta + nombres[i])) sonidos[i].reset(new sf::Sound(buffers[i]));
        else audioCargado = false;
    }
    if (musica.openFromFile(carpeta + "musica.wav")) {
#ifdef SFML_V3
        musica.setLooping(true);
#else
        musica.setLoop(true);
#endif
        musica.setVolume(25.f);
        musica.play();
    }
    return true;
}

void Recursos::reproducir(Efecto efecto) {
    sf::Sound* s = sonidos[static_cast<size_t>(efecto)].get();
    if (sonidoActivo && s) s->play();
}

void Recursos::alternarSonido() {
    sonidoActivo = !sonidoActivo;
    if (sonidoActivo) musica.play(); else musica.pause();
}
