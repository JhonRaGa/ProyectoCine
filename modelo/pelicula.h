// Archivo: modelo/Pelicula.h

#pragma once
#include <string> // Necesario para el título y std::to_string

using namespace std;

class Pelicula {
private:
    string idPelicula; // ej: "PELI001"
    string titulo;
    int duracionMinutos; // Duración en minutos

public:
    // --- Constructor ---
    Pelicula(string id, string tit, int dur) {
        this->idPelicula = id;
        this->titulo = tit;
        this->duracionMinutos = dur;
    }

    // --- Destructor ---
    ~Pelicula() {
        // Vacío, no usa 'new' por sí mismo.
    }

    // --- Métodos "Get" (Obtener datos) ---
    string getIdPelicula() { return this->idPelicula; }
    string getTitulo() { return this->titulo; }
    int getDuracionMinutos() { return this->duracionMinutos; }

    // --- Métodos "Set" (Establecer datos) ---
    // Dejamos el ID constante, pero permitimos cambiar el título o duración
    void setTitulo(string tit) { this->titulo = tit; }
    void setDuracionMinutos(int dur) { this->duracionMinutos = dur; }

    // --- Método Útil ---
    string toString() {
        // std::to_string() convierte el 'int' (duracionMinutos) a 'string'
        return "Pelicula: " + this->titulo + " (ID: " + this->idPelicula + ", Dur: " + std::to_string(this->duracionMinutos) + " min)";
    }
};