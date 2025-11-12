// Archivo: main.cpp
// Punto de entrada del programa.

// 1. Incluimos nuestro Controlador
#include "controlador/Controlador.h"
#include <iostream> // Solo para un mensaje final

using namespace std;

int main() {
    cout << "Iniciando aplicacion..." << endl;

    // 2. Creamos un puntero al Controlador en memoria dinámica
    Controlador* app = new Controlador();

    // 3. Llamamos al método que iniciará el bucle principal
    app->iniciar();

    // 4. Cuando 'iniciar()' termine (al salir del programa),
    //    liberamos la memoria del controlador.
    //    Esto llamará al destructor ~Controlador(), que
    //    limpiará todas las listas (Clientes, Peliculas, etc.)
    delete app;

    cout << "Aplicacion cerrada limpiamente." << endl;
    
    return 0;
}