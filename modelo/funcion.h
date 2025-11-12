// Archivo: modelo/Funcion.h

#pragma once
#include <string>
#include "Pelicula.h" // Necesita saber qué es una Pelicula
#include "Sala.h"     // Necesita saber qué es una Sala

using namespace std;

class Funcion {
private:
    string idFuncion; // ej: "FUNC001"
    string fecha;     // ej: "2025-11-10"
    string hora;      // ej: "19:30"
    
    // --- Punteros a otros objetos ---
    // La Función NO es dueña de la película ni de la sala,
    // solo "apunta" a ellas.
    Pelicula* peliculaProyectada;
    Sala* salaAsignada;

public:
    // --- Constructor ---
    // Recibe los datos y los punteros a los objetos que conecta
    Funcion(string id, string f, string h, Pelicula* peli, Sala* sala) {
        this->idFuncion = id;
        this->fecha = f;
        this->hora = h;
        this->peliculaProyectada = peli;
        this->salaAsignada = sala;
    }

    // --- Destructor ---
    ~Funcion() {
        // ¡Importante! El destructor está VACÍO.
        // Como la Función no creó la Película ni la Sala
        // (no usó 'new' en ellas), NO debe borrarlas (no usa 'delete').
    }

    // --- Métodos "Get" ---
    string getIdFuncion() { return this->idFuncion; }
    string getFecha() { return this->fecha; }
    string getHora() { return this->hora; }
    
    // Devuelve los punteros a los objetos
    Pelicula* getPelicula() { return this->peliculaProyectada; }
    Sala* getSala() { return this->salaAsignada; }

    // --- Método Útil ---
    string toString() {
        // Llama a los métodos 'get' de los objetos apuntados
        string descPeli = this->peliculaProyectada->getTitulo();
        string descSala = "Sala " + std::to_string(this->salaAsignada->getNumeroSala());
        
        return "Funcion: " + this->idFuncion + " (" + this->fecha + " a las " + this->hora + ") \n"
               "\t Pelicula: " + descPeli + "\n"
               "\t " + descSala;
    }
};