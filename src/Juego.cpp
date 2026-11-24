// Implementación de Juego (ver Juego.h)
#include "Juego.h"
#include "Pantallas.h"
#include <iostream>

Juego::Juego()
    : ventana(modoVideo(900, 620), "8-Puzzle - Estructuras de Datos II",
              sf::Style::Titlebar | sf::Style::Close),
      puntajes("puntajes.txt"), cerrar(false) {
    ventana.setFramerateLimit(60);
}

void Juego::irA(std::unique_ptr<Pantalla> pantalla) { pendiente = std::move(pantalla); }

int Juego::ejecutar() {
    if (!recursos.cargar()) return 1;
    puntajes.cargar();
    actual.reset(new PantallaMenu(*this));

    while (ventana.isOpen() && !cerrar) {
#ifdef SFML_V3
        while (const std::optional<sf::Event> evento = ventana.pollEvent()) {
            if (esCierre(*evento)) ventana.close();
            else if (actual) actual->manejarEvento(*evento);
        }
#else
        sf::Event evento;
        while (ventana.pollEvent(evento)) {
            if (esCierre(evento)) ventana.close();
            else if (actual) actual->manejarEvento(evento);
        }
#endif
        if (actual) actual->actualizar();

        ventana.clear(Ui::colorFondo());
        if (actual) actual->dibujar(ventana);
        ventana.display();

        if (pendiente) actual = std::move(pendiente);   // Cambio seguro de pantalla
    }
    ventana.close();
    return 0;
}
