// Archivo: modelo/Cliente.h

#pragma once
#include <string> // Necesitamos <string> para los nombres, etc.

// Usamos 'using namespace std;' en el .h para simplificar
using namespace std;

class Cliente {
private:
    // --- Atributos ---
    string idCliente; // ej: Cédula o ID único
    string nombre;
    string apellido;

public:
    // --- Constructor ---
    Cliente(string id, string nom, string ape) {
        this->idCliente = id;
        this->nombre = nom;
        this->apellido = ape;
    }

    // --- Destructor ---
    ~Cliente() {
        // Por ahora está vacío
    }

    // --- Métodos "Get" (Obtener datos) ---
    string getIdCliente() { return this->idCliente; }
    string getNombre() { return this->nombre; }
    string getApellido() { return this->apellido; }

    // --- Métos "Set" (Establecer datos) ---
    void setNombre(string nom) { this->nombre = nom; }
    void setApellido(string ape) { this->apellido = ape; }

    // --- Métodos Útiles ---
    string toString() {
        return "Cliente: " + this->nombre + " " + this->apellido + " (ID: " + this->idCliente + ")";
    }
};