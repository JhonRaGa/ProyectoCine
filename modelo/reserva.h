// Archivo: modelo/Reserva.h

#pragma once
#include <string>
#include "Cliente.h" // Necesita saber qué es un Cliente
#include "Funcion.h" // Necesita saber qué es una Funcion
#include "Asiento.h" // Necesita saber qué es un Asiento

using namespace std;

class Reserva {
private:
    string idReserva;   // ej: "RES-001"
    
    // --- Punteros de Conexión ---
    // La Reserva "apunta" a todos los objetos que conecta.
    // NO es dueña de ninguno de ellos.
    Cliente* cliente;
    Funcion* funcion;
    Asiento* asientoReservado;
    
    string tipoEntrada; // "VIP" o "General" (lo tomamos del Asiento)

public:
    // --- Constructor ---
    // Recibe el ID de la reserva y los punteros a los objetos
    // que está conectando.
    Reserva(string id, Cliente* c, Funcion* f, Asiento* a) {
        this->idReserva = id;
        this->cliente = c;
        this->funcion = f;
        this->asientoReservado = a;
        
        // Tomamos el tipo del asiento para guardarlo
        this->tipoEntrada = a->getTipo(); 
    }

    // --- Destructor ---
    ~Reserva() {
        // VACÍO. La Reserva NO crea ni destruye Clientes,
        // Funciones o Asientos. Solo los "usa".
    }

    // --- Métodos "Get" ---
    string getIdReserva() { return this->idReserva; }
    string getTipoEntrada() { return this->tipoEntrada; }
    
    Cliente* getCliente() { return this->cliente; }
    Funcion* getFuncion() { return this->funcion; }
    Asiento* getAsiento() { return this->asientoReservado; }

    // --- Método Útil (para el reporte JSON/PDF) ---
    // Esta función será la base para tu exportación
    string toStringParaReporte() {
        string idCliente = this->cliente->getIdCliente();
        string nomCliente = this->cliente->getNombre() + " " + this->cliente->getApellido();
        string peli = this->funcion->getPelicula()->getTitulo();
        string fecha = this->funcion->getFecha();
        string hora = this->funcion->getHora();
        string asiento = this->asientoReservado->getIdAsiento();
        
        return "Reserva: " + this->idReserva + " | Cliente: " + nomCliente + " (ID: " + idCliente + ") "
               "| Pelicula: " + peli + " | Fecha: " + fecha + " " + hora + 
               " | Asiento: " + asiento + " (" + this->tipoEntrada + ")";
    }
};