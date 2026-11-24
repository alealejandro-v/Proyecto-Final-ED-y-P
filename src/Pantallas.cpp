// Implementacion de las pantallas (ver Pantallas.h)
#include "Pantallas.h"
#include "Juego.h"
#include <algorithm>

namespace {
    // Posicion actual del raton relativa a la ventana (para el efecto hover)
    sf::Vector2f posicionRaton(const sf::RenderWindow& v) {
        sf::Vector2i p = sf::Mouse::getPosition(v);
        return sf::Vector2f(static_cast<float>(p.x), static_cast<float>(p.y));
    }
    // Da formato mm:ss.
    std::string formatoTiempo(int s) {
        char b[16];
        std::snprintf(b, sizeof(b), "%02d:%02d", s / 60, s % 60);
        return b;
    }
}

PantallaMenu::PantallaMenu(Juego& j)
    : Pantalla(j),
      btnManual(300, 190, 300, 50, "Modo manual"),
      btnInteligente(300, 252, 300, 50, "Modo inteligente"),
      btnPuntajes(300, 314, 300, 50, "Puntuaciones"),
      btnJugador(300, 376, 300, 50, "Cambiar jugador"),
      btnSonido(300, 438, 300, 50, ""),
      btnSalir(300, 500, 300, 50, "Salir") {}

void PantallaMenu::manejarEvento(const sf::Event& e) {
    float x, y;
    if (!esClicIzquierdo(e, x, y)) return;
    Recursos& r = juego.obtenerRecursos();
    if (btnManual.contiene(x, y)) {
        r.reproducir(Efecto::Clic);
        if (juego.obtenerAlias().empty()) juego.irA(std::unique_ptr<Pantalla>(new PantallaAlias(juego, true)));
        else juego.irA(std::unique_ptr<Pantalla>(new PantallaNivel(juego)));
    } else if (btnInteligente.contiene(x, y)) {
        r.reproducir(Efecto::Clic);
        juego.irA(std::unique_ptr<Pantalla>(new PantallaInteligente(juego)));
    } else if (btnPuntajes.contiene(x, y)) {
        r.reproducir(Efecto::Clic);
        juego.irA(std::unique_ptr<Pantalla>(new PantallaPuntajes(juego)));
    } else if (btnJugador.contiene(x, y)) {
        r.reproducir(Efecto::Clic);
        juego.irA(std::unique_ptr<Pantalla>(new PantallaAlias(juego, false)));
    } else if (btnSonido.contiene(x, y)) {
        r.alternarSonido();
        r.reproducir(Efecto::Clic);
    } else if (btnSalir.contiene(x, y)) {
        juego.salir();
    }
}

void PantallaMenu::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f m = posicionRaton(v);
    Ui::dibujarTexto(v, f, "8-PUZZLE", 450, 50, 64, Ui::colorAcento(), true);
    Ui::dibujarTexto(v, f, "Estructuras de Datos II - Proyecto Final", 450, 125, 20, Ui::colorTexto(), true);
    std::string jugador = juego.obtenerAlias().empty() ? "(sin identificar)"
        : juego.obtenerAlias() + "  -  " + std::to_string(juego.obtenerPuntajes().puntosDe(juego.obtenerAlias())) + " pts";
    Ui::dibujarTexto(v, f, "Jugador: " + jugador, 450, 155, 18, sf::Color(170, 180, 220), true);
    btnSonido.texto = juego.obtenerRecursos().sonidoEstaActivo() ? "Sonido: activado" : "Sonido: silenciado";
    for (const Ui::Boton* b : {&btnManual, &btnInteligente, &btnPuntajes, &btnJugador, &btnSonido, &btnSalir})
        Ui::dibujarBoton(v, f, *b, m.x, m.y);
}

// ============================ PantallaAlias ==================================
PantallaAlias::PantallaAlias(Juego& j, bool alAceptarIrAManual)
    : Pantalla(j), texto(j.obtenerAlias()), irAManual(alAceptarIrAManual),
      btnAceptar(300, 360, 140, 50, "Aceptar"), btnCancelar(460, 360, 140, 50, "Cancelar") {}

void PantallaAlias::aceptar() {
    std::string alias = GestorPuntajes::limpiarAlias(texto);
    if (alias.empty()) {                       // Validación: no se permite alias vacío
        mensaje = "Escribe un alias (1 a 12 caracteres).";
        juego.obtenerRecursos().reproducir(Efecto::Error);
        return;
    }
    juego.establecerAlias(alias);
    juego.obtenerRecursos().reproducir(Efecto::Clic);
    if (irAManual) juego.irA(std::unique_ptr<Pantalla>(new PantallaNivel(juego)));
    else juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
}

void PantallaAlias::manejarEvento(const sf::Event& e) {
    float x, y;
    unsigned c;
    Tecla tecla;
    if (esTexto(e, c)) {
        if (c == 8) { if (!texto.empty()) texto.pop_back(); }                       // Retroceso
        else if (c >= 32 && c <= 126 && c != ';' && texto.size() < 12) texto += static_cast<char>(c);
        mensaje.clear();
    } else if (esTecla(e, tecla)) {
        if (tecla == Tecla::Retorno) aceptar();
        else if (tecla == Tecla::Escape) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    } else if (esClicIzquierdo(e, x, y)) {
        if (btnAceptar.contiene(x, y)) aceptar();
        else if (btnCancelar.contiene(x, y)) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    }
}

void PantallaAlias::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f m = posicionRaton(v);
    Ui::dibujarTexto(v, f, "Identificate", 450, 100, 44, Ui::colorAcento(), true);
    Ui::dibujarTexto(v, f, "Escribe tu alias (se usa para acumular puntos):", 450, 190, 20, Ui::colorTexto(), true);
    sf::RectangleShape caja(sf::Vector2f(360.f, 56.f));
    caja.setPosition(sf::Vector2f(270, 250));
    caja.setFillColor(Ui::colorPanel());
    caja.setOutlineThickness(2);
    caja.setOutlineColor(Ui::colorAcento());
    v.draw(caja);
    Ui::dibujarTexto(v, f, texto + "_", 450, 260, 30, sf::Color::White, true);
    Ui::dibujarTexto(v, f, mensaje, 450, 320, 18, sf::Color(255, 120, 120), true);
    Ui::dibujarBoton(v, f, btnAceptar, m.x, m.y);
    Ui::dibujarBoton(v, f, btnCancelar, m.x, m.y);
}

// ============================ PantallaNivel ==================================
PantallaNivel::PantallaNivel(Juego& j)
    : Pantalla(j), btnNivel1(150, 170, 600, 100, ""), btnNivel2(150, 300, 600, 100, ""),
      btnVolver(350, 450, 200, 50, "Volver") {}

void PantallaNivel::manejarEvento(const sf::Event& e) {
    float x, y;
    Tecla tecla;
    if (esTecla(e, tecla) && tecla == Tecla::Escape)
        juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    if (!esClicIzquierdo(e, x, y)) return;
    if (btnNivel1.contiene(x, y)) { juego.obtenerRecursos().reproducir(Efecto::Clic); juego.irA(std::unique_ptr<Pantalla>(new PantallaManual(juego, 1))); }
    else if (btnNivel2.contiene(x, y)) { juego.obtenerRecursos().reproducir(Efecto::Clic); juego.irA(std::unique_ptr<Pantalla>(new PantallaManual(juego, 2))); }
    else if (btnVolver.contiene(x, y)) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
}

void PantallaNivel::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f m = posicionRaton(v);
    Ui::dibujarTexto(v, f, "Elige el nivel", 450, 70, 44, Ui::colorAcento(), true);
    NivelClasico n1; NivelReto n2;
    const Nivel* niveles[2] = {&n1, &n2};
    const Ui::Boton* botones[2] = {&btnNivel1, &btnNivel2};
    for (int i = 0; i < 2; ++i) {
        sf::RectangleShape r(sf::Vector2f(botones[i]->area.width, botones[i]->area.height));
        r.setPosition(sf::Vector2f(botones[i]->area.left, botones[i]->area.top));
        r.setFillColor(botones[i]->contiene(m.x, m.y) ? sf::Color(60, 68, 105) : Ui::colorPanel());
        r.setOutlineThickness(2); r.setOutlineColor(Ui::colorFicha());
        v.draw(r);
        Ui::dibujarTexto(v, f, niveles[i]->nombre(), 450, botones[i]->area.top + 10, 26, Ui::colorAcento(), true);
        // La descripción tiene dos líneas separadas por '\n'
        std::string d = niveles[i]->descripcion();
        size_t corte = d.find('\n');
        Ui::dibujarTexto(v, f, d.substr(0, corte), 450, botones[i]->area.top + 46, 17, Ui::colorTexto(), true);
        if (corte != std::string::npos)
            Ui::dibujarTexto(v, f, d.substr(corte + 1), 450, botones[i]->area.top + 70, 17, Ui::colorTexto(), true);
    }
    Ui::dibujarBoton(v, f, btnVolver, m.x, m.y);
}

// ============================ PantallaManual =================================
PantallaManual::PantallaManual(Juego& j, int numeroNivel)
    : Pantalla(j), movimientos(0), pistasUsadas(0), optimo(0), limite(0), pistaCelda(-1),
      estado(Estado::Jugando), segundosFinal(0), puntosGanados(0),
      btnPista(570, 330, 290, 45, "Pista (A*)"), btnDeshacer(570, 385, 290, 45, "Deshacer"),
      btnNuevo(570, 440, 290, 45, "Nuevo juego"), btnMenu(570, 495, 290, 45, "Menu") {
    if (numeroNivel == 2) nivel.reset(new NivelReto());
    else nivel.reset(new NivelClasico());
    nuevoJuego();
}

void PantallaManual::nuevoJuego() {
    tablero = nivel->generarInicio(meta);
    HeuristicaManhattan h;
    optimo = BuscadorAEstrella(h).buscar(tablero, meta).pasos();   // Para el límite del nivel
    limite = nivel->limiteMovimientos(optimo);
    historial.vaciar();
    movimientos = 0; pistasUsadas = 0; pistaCelda = -1; puntosGanados = 0;
    estado = Estado::Jugando;
    mensaje = "Haz clic en una ficha junto al espacio libre.";
    reloj.restart();
}

int PantallaManual::segundos() const {
    return estado == Estado::Jugando ? static_cast<int>(reloj.getElapsedTime().asSeconds()) : segundosFinal;
}

void PantallaManual::verificarFin() {
    if (tablero == meta) {
        estado = Estado::Ganado;
        segundosFinal = static_cast<int>(reloj.getElapsedTime().asSeconds());
        puntosGanados = nivel->calcularPuntos(movimientos, segundosFinal, pistasUsadas);
        juego.obtenerPuntajes().registrarPuntos(juego.obtenerAlias(), puntosGanados);
        if (!juego.obtenerPuntajes().guardar()) mensaje = "Aviso: no se pudo guardar el archivo de puntajes.";
        juego.obtenerRecursos().reproducir(Efecto::Victoria);
    } else if (limite > 0 && movimientos >= limite) {
        estado = Estado::Perdido;
        segundosFinal = static_cast<int>(reloj.getElapsedTime().asSeconds());
        juego.obtenerRecursos().reproducir(Efecto::Error);
    }
}

void PantallaManual::intentarMover(int celda) {
    if (estado != Estado::Jugando) return;
    Tablero previo = tablero;
    if (tablero.mover(celda)) {              // Solo se mueve si la ficha toca el espacio libre
        historial.apilar(previo);
        ++movimientos;
        pistaCelda = -1;
        mensaje.clear();
        juego.obtenerRecursos().reproducir(Efecto::Clic);
        verificarFin();
    } else {
        mensaje = "Movimiento no permitido: la ficha debe estar junto al espacio.";
        juego.obtenerRecursos().reproducir(Efecto::Error);
    }
}
