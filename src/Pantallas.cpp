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

void PantallaManual::pedirPista() {
    if (estado != Estado::Jugando) return;
    int permitidas = nivel->pistasPermitidas();
    if (permitidas >= 0 && pistasUsadas >= permitidas) {
        mensaje = "Ya no te quedan pistas en este nivel.";
        juego.obtenerRecursos().reproducir(Efecto::Error);
        return;
    }
    // Árbol de búsqueda con altura controlada (12) y tope de nodos.
    HeuristicaManhattan h;
    ResultadoBusqueda r = BuscadorAEstrella(h, 12, 30000).buscar(tablero, meta);
    if (r.piezas.empty()) { mensaje = "No hay sugerencia disponible."; return; }
    pistaCelda = r.piezas[0];
    ++pistasUsadas;
    mensaje = "Pista: mueve la ficha resaltada.";
    juego.obtenerRecursos().reproducir(Efecto::Pista);
}

void PantallaManual::deshacer() {
    if (estado != Estado::Jugando || historial.estaVacia()) {
        juego.obtenerRecursos().reproducir(Efecto::Error);
        return;
    }
    tablero = historial.desapilar();
    ++movimientos;                           // Deshacer cuenta como movimiento (evita abusos)
    pistaCelda = -1;
    mensaje = "Movimiento deshecho (cuenta como movimiento).";
    verificarFin();
}

void PantallaManual::manejarEvento(const sf::Event& e) {
    float x, y;
    Tecla tecla;
    if (esTecla(e, tecla)) {
        if (tecla == Tecla::Escape) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
        else if (tecla == Tecla::U) deshacer();
        else if (tecla == Tecla::H) pedirPista();
        else if (tecla == Tecla::N) nuevoJuego();
        return;
    }
    if (!esClicIzquierdo(e, x, y)) return;
    if (btnPista.contiene(x, y)) pedirPista();
    else if (btnDeshacer.contiene(x, y)) deshacer();
    else if (btnNuevo.contiene(x, y)) { juego.obtenerRecursos().reproducir(Efecto::Clic); nuevoJuego(); }
    else if (btnMenu.contiene(x, y)) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    else {
        int celda = Ui::celdaEn(x, y, 60, 110, 150);
        if (celda >= 0) intentarMover(celda);
    }
}

void PantallaManual::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f m = posicionRaton(v);
    Ui::dibujarTexto(v, f, nivel->nombre(), 60, 30, 32, Ui::colorAcento());
    Ui::dibujarTablero(v, f, tablero, 60, 110, 150, pistaCelda);

    std::string mov = "Movimientos: " + std::to_string(movimientos) + (limite > 0 ? " / " + std::to_string(limite) : "");
    int permitidas = nivel->pistasPermitidas();
    std::string pis = "Pistas usadas: " + std::to_string(pistasUsadas) + (permitidas >= 0 ? " / " + std::to_string(permitidas) : "");
    Ui::dibujarTexto(v, f, "Jugador: " + juego.obtenerAlias(), 570, 100, 20, Ui::colorTexto());
    Ui::dibujarTexto(v, f, mov, 570, 140, 20, Ui::colorTexto());
    Ui::dibujarTexto(v, f, "Tiempo: " + formatoTiempo(segundos()), 570, 175, 20, Ui::colorTexto());
    Ui::dibujarTexto(v, f, pis, 570, 210, 20, Ui::colorTexto());
    Ui::dibujarTexto(v, f, "Minimo posible: " + std::to_string(optimo) + " mov", 570, 245, 20, sf::Color(170, 180, 220));
    Ui::dibujarTexto(v, f, "Teclas: H pista, U deshacer, N nuevo", 570, 285, 15, sf::Color(150, 158, 190));

    btnPista.habilitado = (estado == Estado::Jugando);
    btnDeshacer.habilitado = (estado == Estado::Jugando && !historial.estaVacia());
    for (const Ui::Boton* b : {&btnPista, &btnDeshacer, &btnNuevo, &btnMenu}) Ui::dibujarBoton(v, f, *b, m.x, m.y);

    Ui::dibujarTexto(v, f, mensaje, 60, 585, 18, Ui::colorAcento());

    if (estado != Estado::Jugando) {          // Cartel de fin de partida sobre el tablero
        sf::RectangleShape velo(sf::Vector2f(450.f, 450.f));
        velo.setPosition(sf::Vector2f(60, 110));
        velo.setFillColor(sf::Color(0, 0, 0, 170));
        v.draw(velo);
        if (estado == Estado::Ganado) {
            Ui::dibujarTexto(v, f, "Ganaste!", 285, 220, 52, Ui::colorAcento(), true);
            Ui::dibujarTexto(v, f, "+" + std::to_string(puntosGanados) + " puntos", 285, 295, 30, sf::Color::White, true);
            Ui::dibujarTexto(v, f, "Total: " + std::to_string(juego.obtenerPuntajes().puntosDe(juego.obtenerAlias())), 285, 340, 22, Ui::colorTexto(), true);
        } else {
            Ui::dibujarTexto(v, f, "Sin movimientos", 285, 230, 40, sf::Color(255, 120, 120), true);
            Ui::dibujarTexto(v, f, "Llegaste al limite del nivel", 285, 295, 22, sf::Color::White, true);
        }
    }
}

// ========================== PantallaInteligente ==============================
PantallaInteligente::PantallaInteligente(Juego& j)
    : Pantalla(j), fase(Fase::Configurando), seleccionInicio(-1), seleccionMeta(-1),
      paso(0), automatico(false),
      btnAleatorio(35, 520, 190, 50, "Inicio aleatorio"), btnMetaClasica(245, 520, 190, 50, "Meta clasica"),
      btnResolver(455, 520, 190, 50, "Resolver"), btnMenu(665, 520, 190, 50, "Menu"),
      btnAnterior(540, 300, 150, 45, "Anterior"), btnSiguiente(710, 300, 150, 45, "Siguiente"),
      btnAuto(540, 360, 320, 45, "Reproducir"), btnReconfigurar(540, 420, 320, 45, "Reconfigurar"),
      btnMenu2(540, 480, 320, 45, "Menu") {
    inicio = Tablero::aleatorioResoluble(meta);   // Punto de inicio aleatorio
    mensaje = "Clic en dos casillas del mismo tablero para intercambiarlas.";
}

void PantallaInteligente::resolver() {
    if (!Tablero::sonConectables(inicio, meta)) {   // Validación: sin solución posible
        mensaje = "Con ese inicio y esa meta NO existe solucion. Cambia alguno.";
        juego.obtenerRecursos().reproducir(Efecto::Error);
        return;
    }
    HeuristicaManhattan h;
    resultado = BuscadorAEstrella(h).buscar(inicio, meta);   // A* completo
    if (!resultado.resuelto) { mensaje = "No se encontro solucion."; return; }
    paso = 0;
    automatico = false;
    fase = Fase::Reproduciendo;
    juego.obtenerRecursos().reproducir(Efecto::Pista);
}

void PantallaInteligente::clicConfiguracion(float x, float y) {
    Recursos& r = juego.obtenerRecursos();
    if (btnAleatorio.contiene(x, y)) { inicio = Tablero::aleatorioResoluble(meta); seleccionInicio = -1; r.reproducir(Efecto::Clic); return; }
    if (btnMetaClasica.contiene(x, y)) { meta = Tablero(); seleccionMeta = -1; r.reproducir(Efecto::Clic); return; }
    if (btnResolver.contiene(x, y)) { resolver(); return; }
    if (btnMenu.contiene(x, y)) { juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego))); return; }

    int ci = Ui::celdaEn(x, y, 90, 150, 90);      // Tablero de inicio
    int cm = Ui::celdaEn(x, y, 540, 150, 90);     // Tablero de meta
    if (ci >= 0) {
        if (seleccionInicio == -1) seleccionInicio = ci;
        else { inicio.intercambiar(seleccionInicio, ci); seleccionInicio = -1; }
        r.reproducir(Efecto::Clic);
    } else if (cm >= 0) {
        if (seleccionMeta == -1) seleccionMeta = cm;
        else { meta.intercambiar(seleccionMeta, cm); seleccionMeta = -1; }
        r.reproducir(Efecto::Clic);
    }
}

void PantallaInteligente::clicReproduccion(float x, float y) {
    Recursos& r = juego.obtenerRecursos();
    int total = resultado.pasos();
    if (btnSiguiente.contiene(x, y)) { if (paso < total) { ++paso; r.reproducir(Efecto::Clic); } }
    else if (btnAnterior.contiene(x, y)) { if (paso > 0) { --paso; r.reproducir(Efecto::Clic); } }
    else if (btnAuto.contiene(x, y)) { automatico = !automatico; relojAuto.restart(); r.reproducir(Efecto::Clic); }
    else if (btnReconfigurar.contiene(x, y)) { fase = Fase::Configurando; automatico = false; mensaje = "Clic en dos casillas del mismo tablero para intercambiarlas."; }
    else if (btnMenu2.contiene(x, y)) juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
}

void PantallaInteligente::manejarEvento(const sf::Event& e) {
    float x, y;
    Tecla tecla;
    if (esTecla(e, tecla) && tecla == Tecla::Escape)
        juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    else if (esClicIzquierdo(e, x, y)) {
        if (fase == Fase::Configurando) clicConfiguracion(x, y);
        else clicReproduccion(x, y);
    }
}

void PantallaInteligente::actualizar() {
    if (fase != Fase::Reproduciendo || !automatico) return;
    if (relojAuto.getElapsedTime().asSeconds() >= 0.6f) {   // Avanza un paso cada 0.6 s
        relojAuto.restart();
        if (paso < resultado.pasos()) { ++paso; juego.obtenerRecursos().reproducir(Efecto::Clic); }
        else automatico = false;
    }
}

void PantallaInteligente::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f mouse = posicionRaton(v);
    Ui::dibujarTexto(v, f, "Modo inteligente", 450, 25, 38, Ui::colorAcento(), true);

    if (fase == Fase::Configurando) {
        Ui::dibujarTexto(v, f, "INICIO", 225, 105, 24, Ui::colorTexto(), true);
        Ui::dibujarTexto(v, f, "META", 675, 105, 24, Ui::colorTexto(), true);
        Ui::dibujarTablero(v, f, inicio, 90, 150, 90, -1, seleccionInicio);
        Ui::dibujarTablero(v, f, meta, 540, 150, 90, -1, seleccionMeta);
        Ui::dibujarTexto(v, f, "->", 450, 255, 40, Ui::colorTexto(), true);
        bool ok = Tablero::sonConectables(inicio, meta);
        Ui::dibujarTexto(v, f, ok ? "Estado: tiene solucion" : "Estado: NO tiene solucion (cambia inicio o meta)",
                         450, 450, 22, ok ? sf::Color(120, 255, 160) : sf::Color(255, 120, 120), true);
        Ui::dibujarTexto(v, f, "El cuadro vacio tambien se puede intercambiar.", 450, 410, 16, sf::Color(150, 158, 190), true);
        Ui::dibujarTexto(v, f, mensaje, 450, 485, 18, Ui::colorAcento(), true);
        for (const Ui::Boton* b : {&btnAleatorio, &btnMetaClasica, &btnResolver, &btnMenu})
            Ui::dibujarBoton(v, f, *b, mouse.x, mouse.y);
    } else {
        int total = resultado.pasos();
        int celdaSiguiente = (paso < total) ? resultado.piezas[paso] : -1;
        Ui::dibujarTablero(v, f, resultado.camino[paso], 80, 110, 130, celdaSiguiente);
        Ui::dibujarTexto(v, f, "Paso " + std::to_string(paso) + " de " + std::to_string(total), 540, 110, 26, Ui::colorTexto());
        Ui::dibujarTexto(v, f, paso < total ? "Siguiente: mover la ficha " + std::to_string(resultado.camino[paso].obtener(celdaSiguiente))
                                            : "Meta alcanzada", 540, 150, 20, Ui::colorAcento());
        Ui::dibujarTexto(v, f, "Heuristica: Distancia Manhattan", 540, 190, 17, sf::Color(170, 180, 220));
        Ui::dibujarTexto(v, f, "Nodos generados: " + std::to_string(resultado.nodosGenerados), 540, 218, 17, sf::Color(170, 180, 220));
        Ui::dibujarTexto(v, f, "Nodos expandidos: " + std::to_string(resultado.nodosExpandidos), 540, 246, 17, sf::Color(170, 180, 220));
        btnAuto.texto = automatico ? "Pausar" : "Reproducir";
        btnAnterior.habilitado = paso > 0;
        btnSiguiente.habilitado = paso < total;
        for (const Ui::Boton* b : {&btnAnterior, &btnSiguiente, &btnAuto, &btnReconfigurar, &btnMenu2})
            Ui::dibujarBoton(v, f, *b, mouse.x, mouse.y);
    }
}

// ========================== PantallaPuntajes =================================
PantallaPuntajes::PantallaPuntajes(Juego& j) : Pantalla(j), btnVolver(350, 555, 200, 45, "Volver") {}

void PantallaPuntajes::manejarEvento(const sf::Event& e) {
    float x, y;
    Tecla tecla;
    if (esTecla(e, tecla) && tecla == Tecla::Escape)
        juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
    else if (esClicIzquierdo(e, x, y) && btnVolver.contiene(x, y))
        juego.irA(std::unique_ptr<Pantalla>(new PantallaMenu(juego)));
}

void PantallaPuntajes::dibujar(sf::RenderWindow& v) {
    const sf::Font& f = juego.obtenerRecursos().fuente();
    sf::Vector2f m = posicionRaton(v);
    Ui::dibujarTexto(v, f, "Puntuaciones", 450, 25, 44, Ui::colorAcento(), true);
    Ui::dibujarTexto(v, f, "#", 150, 100, 20, sf::Color(170, 180, 220));
    Ui::dibujarTexto(v, f, "Jugador", 220, 100, 20, sf::Color(170, 180, 220));
    Ui::dibujarTexto(v, f, "Puntos", 520, 100, 20, sf::Color(170, 180, 220));
    Ui::dibujarTexto(v, f, "Ultima partida", 650, 100, 20, sf::Color(170, 180, 220));
    std::vector<RegistroPuntaje> reporte = juego.obtenerPuntajes().reporteOrdenado();
    if (reporte.empty())
        Ui::dibujarTexto(v, f, "Aun no hay puntuaciones. Juega en modo manual.", 450, 250, 22, Ui::colorTexto(), true);
    for (size_t i = 0; i < reporte.size() && i < 12; ++i) {
        float y = 135.f + 33.f * static_cast<float>(i);
        sf::Color c = (reporte[i].alias == juego.obtenerAlias()) ? Ui::colorAcento() : Ui::colorTexto();
        Ui::dibujarTexto(v, f, std::to_string(i + 1), 150, y, 20, c);
        Ui::dibujarTexto(v, f, reporte[i].alias, 220, y, 20, c);
        Ui::dibujarTexto(v, f, std::to_string(reporte[i].puntos), 520, y, 20, c);
        Ui::dibujarTexto(v, f, reporte[i].fecha, 650, y, 20, c);
    }
    Ui::dibujarBoton(v, f, btnVolver, m.x, m.y);
}
