// Archivo: modelo/estructuras/pila.h

#pragma once
#include "Nodo.h" // Seguimos usando el mismo Nodo

template <typename T>
class Pila {
private:
    Nodo<T>* cabeza; // Solo necesitamos un puntero: la "cima" de la pila
    int tamano;

public:
    // Constructor
    Pila() {
        cabeza = nullptr;
        tamano = 0;
    }

    // Destructor
    ~Pila() {
        while (!estaVacia()) {
            desapilar();
        }
    }

    // --- Funciones Propias ---

    // Tu "push" personalizado
    void apilar(T dato) {
        // Es IDÉNTICO a 'insertarAlInicio' de la Lista
        Nodo<T>* nuevo = new Nodo<T>(dato);
        nuevo->setSiguiente(cabeza);
        cabeza = nuevo;
        tamano++;
    }

    // Tu "pop" personalizado
    void desapilar() {
        // Es IDÉNTICO a 'eliminarDelInicio' de la Lista
        if (!estaVacia()) {
            Nodo<T>* nodoAEliminar = cabeza;
            cabeza = cabeza->getSiguiente();
            delete nodoAEliminar;
            tamano--;
        }
    }

    // --- Funciones Auxiliares ---

    // Devuelve el dato de la cima sin eliminarlo
    T getCima() {
        if (!estaVacia()) {
            return cabeza->getDato();
        }
        return T(); // Devuelve un valor por defecto
    }

    bool estaVacia() {
        return (cabeza == nullptr);
    }

    int getTamano() {
        return tamano;
    }
};