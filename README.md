# 8-Puzzle con A* — Estructuras de Datos II (UAA)

Juego del 8-puzzle en C++ con interfaz gráfica (SFML), dos modos de juego, dos niveles,
sugerencia de movimientos y solución automática con el algoritmo A* (distancia Manhattan).

# Integrante: Edgar Alejandro Vázquez Haro  
Profesor: Eduardo Serna-Pérez ·
Carrera: Ing. en Sistemas Computacionales - Semestre: 3 - Grupo: A

# Requisitos del sistema
- Compilador C++17 (g++ 9 o superior / MinGW-w64 / MSVC 2019+)
- SFML 2.5, 2.6 o 3.x (módulos graphics, window, audio, system). El código compila con ambas versiones (capa `src/Compat.h`)
- Windows, Linux o macOS con tarjeta de audio opcional (sin audio el juego sigue funcionando)

# Instalación y ejecución
Windows (MSYS2 / MinGW-w64) - pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml make
 - make
 - puzzle8.exe

# Estructura del repositorio

src/      código fuente (.h/.cpp)       tests/   pruebas del núcleo
assets/   fuente y sonidos              docs/    documentación (PDF + Markdown)
