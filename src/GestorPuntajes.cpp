// Implementación de GestorPuntajes (ver GestorPuntajes.h)
#include "GestorPuntajes.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>

GestorPuntajes::GestorPuntajes(const std::string& ruta) : rutaArchivo(ruta) {}

std::string GestorPuntajes::minusculas(const std::string& s) {
    std::string r = s;
    for (char& c : r) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return r;
}

bool GestorPuntajes::cargar() {
    registros.clear();
    std::ifstream archivo(rutaArchivo);
    if (!archivo) return false;                    // Primer uso: aún no existe
    std::string linea;
    while (std::getline(archivo, linea)) {
        size_t p1 = linea.find(';');
        size_t p2 = (p1 == std::string::npos) ? p1 : linea.find(';', p1 + 1);
        if (p2 == std::string::npos) continue;     // Línea mal formada: se ignora
        RegistroPuntaje r;
        r.alias = linea.substr(0, p1);
        r.puntos = std::atol(linea.substr(p1 + 1, p2 - p1 - 1).c_str());
        r.fecha = linea.substr(p2 + 1);
        if (!r.fecha.empty() && r.fecha.back() == '\r') r.fecha.pop_back();
        if (!r.alias.empty()) registros.push_back(r);
    }
    return true;
}

bool GestorPuntajes::guardar() const {
    std::ofstream archivo(rutaArchivo, std::ios::trunc);
    if (!archivo) return false;
    for (const RegistroPuntaje& r : registros)
        archivo << r.alias << ';' << r.puntos << ';' << r.fecha << '\n';
    return static_cast<bool>(archivo);
}

void GestorPuntajes::registrarPuntos(const std::string& alias, long puntos) {
    std::string limpio = limpiarAlias(alias);
    if (limpio.empty()) return;
    for (RegistroPuntaje& r : registros) {
        if (minusculas(r.alias) == minusculas(limpio)) {   // Jugador existente: acumula
            r.puntos += puntos;
            r.fecha = fechaActual();
            return;
        }
    }
    registros.push_back({limpio, puntos, fechaActual()});  // Jugador nuevo
}

long GestorPuntajes::puntosDe(const std::string& alias) const {
    for (const RegistroPuntaje& r : registros)
        if (minusculas(r.alias) == minusculas(alias)) return r.puntos;
    return 0;
}

std::vector<RegistroPuntaje> GestorPuntajes::reporteOrdenado() const {
    std::vector<RegistroPuntaje> copia = registros;
    std::stable_sort(copia.begin(), copia.end(),
                     [](const RegistroPuntaje& a, const RegistroPuntaje& b) { return a.puntos > b.puntos; });
    return copia;
}

std::string GestorPuntajes::limpiarAlias(const std::string& alias) {
    std::string r;
    for (char c : alias)
        if (c != ';' && std::isprint(static_cast<unsigned char>(c))) r += c;
    size_t ini = r.find_first_not_of(' ');
    if (ini == std::string::npos) return "";
    size_t fin = r.find_last_not_of(' ');
    return r.substr(ini, fin - ini + 1);
}

std::string GestorPuntajes::fechaActual() {
    std::time_t t = std::time(nullptr);
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", std::localtime(&t));
    return buffer;
}
