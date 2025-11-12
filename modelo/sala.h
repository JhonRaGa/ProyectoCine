// Archivo: modelo/Sala.h

#pragma once
#include <string>
#include "Asiento.h" // Incluimos la clase Asiento
#include "estructuras/lista.h" // ¡Incluimos nuestra LISTA!

using namespace std;

class Sala {
private:
    int numeroSala; // ej: 1, 2, 3
    Lista<Asiento*> listaDeAsientos; // ¡Una Sala TIENE UNA Lista de punteros a Asiento!

public:
    // --- Constructor ---
    // Recibe el número de sala
    Sala(int num) {
        this->numeroSala = num;
        // La listaDeAsientos se crea vacía automáticamente
    }

    // --- Destructor ---
    // ¡IMPORTANTE! La Sala es "dueña" de sus asientos.
    // Cuando la Sala se destruye, debe destruir los asientos que creó.
    ~Sala() {
        // Recorremos la lista y borramos cada Asiento*
        Nodo<Asiento*>* actual = listaDeAsientos.getCabeza();
        while (actual != nullptr) {
            delete actual->getDato(); // Borramos el Asiento
            actual = actual->getSiguiente();
        }
        // El destructor de la Lista (~Lista) se llamará solo
        // y borrará los Nodos.
    }

    // --- Métodos "Get" ---
    int getNumeroSala() { return this->numeroSala; }
    
    // Damos acceso a la lista de asientos para que el
    // Controlador pueda buscar asientos libres
    Lista<Asiento*>& getListaDeAsientos() {
        return this->listaDeAsientos;
    }

    // --- Métodos de Lógica de Negocio ---

    // Función para "poblar" la sala con asientos al crearla
    // ej: 10 asientos VIP ("V1" a "V10") y 20 Generales ("G1" a "G20")
    void agregarAsiento(string id, string tipo) {
        Asiento* nuevoAsiento = new Asiento(id, tipo);
        this->listaDeAsientos.insertarAlInicio(nuevoAsiento);
    }
    
    // Busca un asiento por ID y lo marca como ocupado
    // Retorna 'true' si lo logró, 'false' si no (ej: no existe o ya estaba ocupado)
    bool ocuparAsiento(string idAsiento) {
        Nodo<Asiento*>* actual = listaDeAsientos.getCabeza();
        while (actual != nullptr) {
            Asiento* asiento = actual->getDato();
            if (asiento->getIdAsiento() == idAsiento) {
                if (asiento->estaOcupado()) {
                    return false; // Ya estaba ocupado
                } else {
                    asiento->ocupar();
                    return true; // ¡Se ocupó con éxito!
                }
            }
            actual = actual->getSiguiente();
        }
        return false; // No se encontró el asiento
    }
};