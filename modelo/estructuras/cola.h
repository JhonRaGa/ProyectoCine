// Archivo: modelo/estructuras/Cola.h

#pragma once
#include "Nodo.h" // Seguimos usando el mismo Nodo

template <typename T>
class Cola {
private:
    Nodo<T>* cabeza; // Puntero al INICIO de la fila (por donde salen)
    Nodo<T>* final;  // Puntero al FINAL de la fila (por donde entran)
    int tamano;

public:
    // Constructor
    Cola() {
        cabeza = nullptr;
        final = nullptr; // Ambos empiezan nulos
        tamano = 0;
    }

    // Destructor (similar al de Lista, va desencolando)
    ~Cola() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    // --- Funciones Propias ---

    // Tu "push" personalizado (agrega al final)
    void encolar(T dato) {
        // 1. Crear el nuevo nodo
        Nodo<T>* nuevo = new Nodo<T>(dato);
        
        // 2. Comprobar si la cola está vacía
        if (estaVacia()) {
            // Si está vacía, el nuevo nodo es la cabeza Y el final
            cabeza = nuevo;
            final = nuevo;
        } else {
            // Si no está vacía, el 'siguiente' del antiguo final es el nuevo
            final->setSiguiente(nuevo);
            // Ahora, el 'final' es el nuevo nodo
            final = nuevo;
        }
        tamano++;
    }

    // Tu "pop" personalizado (elimina del inicio)
    void desencolar() {
        if (!estaVacia()) {
            // 1. Guardar puntero al nodo a eliminar (la cabeza)
            Nodo<T>* nodoAEliminar = cabeza;
            
            // 2. Mover la 'cabeza' al siguiente
            cabeza = cabeza->getSiguiente();
            
            // 3. ¡Importante! Si la cabeza se vuelve nula,
            // significa que la cola quedó vacía,
            // así que 'final' también debe ser nulo.
            if (cabeza == nullptr) {
                final = nullptr;
            }
            
            // 4. Borrar el nodo
            delete nodoAEliminar;
            tamano--;
        }
    }

    // --- Funciones Auxiliares ---

    // Devuelve el dato del frente sin eliminarlo
    T getFrente() {
        if (!estaVacia()) {
            return cabeza->getDato();
        }
        // Manejo de error básico (en un proyecto real,
        // lanzarías una excepción)
        return T(); // Devuelve un valor por defecto del tipo T
    }

    bool estaVacia() {
        return (cabeza == nullptr);
    }

    int getTamano() {
        return tamano;
    }
};