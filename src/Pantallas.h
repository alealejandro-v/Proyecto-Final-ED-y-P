/* Pantallas del juego (todas derivan de Pantalla):
    PantallaMenu, PantallaAlias, PantallaNivel, PantallaManual,
   PantallaInteligente y PantallaPuntajes */
   
#ifndef PANTALLAS_H
#define PANTALLAS_H

#include "Pantalla.h"
#include "Ui.h"
#include "Tablero.h"
#include "Buscador.h"
#include "Nivel.h"
#include "Estructuras.h"
#include <memory>
#include <string>

// Menú principal.
class PantallaMenu : public Pantalla {
private:
    Ui::Boton btnManual, btnInteligente, btnPuntajes, btnJugador, btnSonido, btnSalir;
public:
    explicit PantallaMenu(Juego& j);
    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;
};

// Captura del alias del jugador (validada: 1 a 12 caracteres imprimibles, sin ';').
class PantallaAlias : public Pantalla {
private:
    std::string texto;
    bool irAManual;          // Destino al aceptar: selección de nivel o menú
    std::string mensaje;
    Ui::Boton btnAceptar, btnCancelar;
    void aceptar();
public:
    PantallaAlias(Juego& j, bool alAceptarIrAManual);
    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;
};

// Selección del nivel del modo manual.
class PantallaNivel : public Pantalla {
private:
    Ui::Boton btnNivel1, btnNivel2, btnVolver;
public:
    explicit PantallaNivel(Juego& j);
    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;
};

// Modo manual: el jugador mueve las fichas con clic; hay pistas (A*), deshacer y puntaje.
class PantallaManual : public Pantalla {
private:
    enum class Estado { Jugando, Ganado, Perdido };

    std::unique_ptr<Nivel> nivel;     // Reglas del nivel (polimórfico)
    Tablero meta;
    Tablero tablero;
    Pila<Tablero> historial;          // Estados previos para "Deshacer"
    int movimientos, pistasUsadas, optimo, limite, pistaCelda;
    Estado estado;
    sf::Clock reloj;
    int segundosFinal;
    long puntosGanados;
    std::string mensaje;
    Ui::Boton btnPista, btnDeshacer, btnNuevo, btnMenu;

    void nuevoJuego();                // Crea una partida aleatoria según el nivel
    void intentarMover(int celda);    // Procesa un clic sobre una celda
    void pedirPista();                // Sugiere un movimiento con A* de árbol acotado
    void deshacer();                  // Regresa al estado previo (cuenta como movimiento)
    void verificarFin();              // Detecta victoria o derrota
    int segundos() const;             // Tiempo transcurrido de la partida
public:
    PantallaManual(Juego& j, int numeroNivel);
    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;
};

// Modo inteligente: el usuario fija inicio y meta y visualiza la solución paso a paso.
class PantallaInteligente : public Pantalla {
private:
    enum class Fase { Configurando, Reproduciendo };

    Fase fase;
    Tablero inicio, meta;
    int seleccionInicio, seleccionMeta;   // Primera celda elegida para intercambiar (-1 = ninguna)
    ResultadoBusqueda resultado;
    int paso;                              // Paso mostrado durante la reproducción
    bool automatico;
    sf::Clock relojAuto;
    std::string mensaje;
    Ui::Boton btnAleatorio, btnMetaClasica, btnResolver, btnMenu;
    Ui::Boton btnAnterior, btnSiguiente, btnAuto, btnReconfigurar, btnMenu2;

    void resolver();                       // Ejecuta A* completo y pasa a reproducción
    void clicConfiguracion(float x, float y);
    void clicReproduccion(float x, float y);
public:
    explicit PantallaInteligente(Juego& j);
    void manejarEvento(const sf::Event& evento) override;
    void actualizar() override;
    void dibujar(sf::RenderWindow& ventana) override;
};

// Reporte de jugadores ordenado de mayor a menor puntuación.
class PantallaPuntajes : public Pantalla {
private:
    Ui::Boton btnVolver;
public:
    explicit PantallaPuntajes(Juego& j);
    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;
};

#endif
