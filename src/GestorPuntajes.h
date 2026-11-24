#ifndef GESTORPUNTAJES_H
#define GESTORPUNTAJES_H

#include <string>
#include <vector>

struct RegistroPuntaje {
    std::string alias;
    long puntos;
    std::string fecha;      // Fecha de la última partida
};

class GestorPuntajes {
private:
    std::string rutaArchivo;
    std::vector<RegistroPuntaje> registros;

    static std::string minusculas(const std::string& s);

public:
    explicit GestorPuntajes(const std::string& ruta);

    bool cargar();                                  // Lee el archivo (si existe)
    bool guardar() const;                           // Escribe todos los registros
    // Suma puntos al jugador (lo crea si no existe) y actualiza su fecha.
    void registrarPuntos(const std::string& alias, long puntos);
    long puntosDe(const std::string& alias) const;  // Puntos acumulados (0 si no existe)
    // Copia de los registros ordenada de mayor a menor puntuación.
    std::vector<RegistroPuntaje> reporteOrdenado() const;

    // Limpia un alias: quita espacios extremos y caracteres no permitidos (; y control).
    static std::string limpiarAlias(const std::string& alias);
    static std::string fechaActual();               // AAAA-MM-DD
};

#endif