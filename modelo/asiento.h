// Archivo: modelo/Asiento.h

#pragma once
#include <string>

using namespace std;

class Asiento {
private:
    string idAsiento; // ej: "A1", "F10"
    string tipo;      // "General" o "VIP"
    bool ocupado;     // true si está reservado, false si está libre

public:
    // --- Constructor ---
    Asiento(string id, string t) {
        this->idAsiento = id;
        this->tipo = t;
        this->ocupado = false; // Todos los asientos empiezan libres
    }

    // --- Destructor ---
    ~Asiento() {}

    // --- Métodos "Get" ---
    string getIdAsiento() { return this->idAsiento; }
    string getTipo() { return this->tipo; }
    bool estaOcupado() { return this->ocupado; }

    // --- Métodos "Set" ---
    // El ID y el Tipo no deberían cambiar
    
    // Función para cambiar el estado
    void ocupar() { this->ocupado = true; }
    void liberar() { this->ocupado = false; }

    // --- Método Útil ---
    string toString() {
        string estado = this->ocupado ? "Ocupado" : "Libre"; // Operador ternario
        return "[Asiento: " + this->idAsiento + " (" + this->tipo + ") - " + estado + "]";
    }
};