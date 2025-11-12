// Archivo: controlador/Controlador.h

#pragma once

// Incluimos TODAS las estructuras y TODAS las clases del Modelo
#include "../modelo/estructuras/lista.h"
#include "../modelo/estructuras/cola.h"
#include "../modelo/estructuras/pila.h"

#include "../modelo/Cliente.h"
#include "../modelo/Pelicula.h"
#include "../modelo/Asiento.h"
#include "../modelo/Sala.h"
#include "../modelo/Funcion.h"
#include "../modelo/Reserva.h"

// También necesitará iostream y string para sus funciones
#include <iostream>
#include <string>

using namespace std;

class Controlador {
private:
    // --- ATRIBUTOS (LOS DATOS PRINCIPALES) ---
    Lista<Cliente*> listaClientes;
    Lista<Pelicula*> listaPeliculas;
    Lista<Sala*> listaSalas;
    Lista<Funcion*> listaFunciones;
    Lista<Reserva*> listaReservas;
    
    // Contadores para IDs únicos
    int contadorClientes;
    int contadorPeliculas; 
    int contadorSalas; 
    int contadorFunciones; 
    int contadorReservas; // <-- LÍNEA NUEVA
    // (otros contadores)
    
    // --- MÉTODOS PRIVADOS (VALIDACIÓN) ---
    bool esSoloNumeros(const string& str);
    bool esSoloLetras(const string& str);
    bool validarCedulaEcuatoriana(const string& cedula);
    
    // --- MÉTODOS PRIVADOS (BÚSQUEDA) ---
    // ¡Nuevas funciones de ayuda para buscar en listas!
    // Devuelven un puntero al objeto si lo encuentran, o 'nullptr' si no.
    Pelicula* buscarPeliculaPorId(string id);
    Sala* buscarSalaPorNumero(int num);
    Cliente* buscarClientePorId(string id); // <-- LÍNEA NUEVA
    Funcion* buscarFuncionPorId(string id); // <-- LÍNEA NUEVA
    Asiento* buscarAsientoPorId(Sala* sala, string id); // <-- LÍNEA NUEVA
    
    // --- MÉTODOS PRIVADOS (LÓGICA INTERNA) ---
    void manejarRegistroCliente();
    void manejarVerFunciones();
    void manejarRealizarReserva();
    void manejarVerReporte();
    void manejarExportarJson();
    // (Funciones de Admin)
    void manejarRegistroPelicula();
    void manejarRegistroSala(); 
    void manejarRegistroFuncion();


public:
    // --- CONSTRUCTOR Y DESTRUCTOR ---
    Controlador() {
        contadorClientes = 0;
        contadorPeliculas = 0; 
        contadorSalas = 0; 
        contadorFunciones = 0; 
        contadorReservas = 0; // <-- LÍNEA NUEVA
        // (inicializar otros contadores)
    }

    ~Controlador() {
        // ... (Tu código de limpieza ~Controlador() no cambia) ...
        // (Borrar Clientes, Peliculas, Salas, Funciones, Reservas)
        // 1. Borrar Clientes
        Nodo<Cliente*>* nodoCli = listaClientes.getCabeza();
        while (nodoCli != nullptr) {
            delete nodoCli->getDato();
            nodoCli = nodoCli->getSiguiente();
        }
        // 2. Borrar Películas
        Nodo<Pelicula*>* nodoPeli = listaPeliculas.getCabeza();
        while (nodoPeli != nullptr) {
            delete nodoPeli->getDato();
            nodoPeli = nodoPeli->getSiguiente();
        }
        // 3. Borrar Salas
        Nodo<Sala*>* nodoSala = listaSalas.getCabeza();
        while (nodoSala != nullptr) {
            delete nodoSala->getDato();
            nodoSala = nodoSala->getSiguiente();
        }
        // 4. Borrar Funciones
        Nodo<Funcion*>* nodoFunc = listaFunciones.getCabeza();
        while (nodoFunc != nullptr) {
            delete nodoFunc->getDato();
            nodoFunc = nodoFunc->getSiguiente();
        }
        // 5. Borrar Reservas
        Nodo<Reserva*>* nodoRes = listaReservas.getCabeza();
        while (nodoRes != nullptr) {
            delete nodoRes->getDato();
            nodoRes = nodoRes->getSiguiente();
        }
    }

    // --- MÉTODO PÚBLICO PRINCIPAL ---
    void iniciar(); // El bucle principal de la aplicación

};