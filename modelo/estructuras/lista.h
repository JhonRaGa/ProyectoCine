// Archivo: modelo/estructuras/Lista.h

#pragma once
#include "Nodo.h" // Incluimos la definición de nuestro Nodo
#include <iostream> // Solo para una función de mostrar (luego irá en la Vista)

template <typename T>
class Lista {
private:
    Nodo<T>* cabeza; // Puntero al PRIMER nodo de la lista
    int tamano;      // Contador para saber cuántos elementos hay

public:
    // Constructor
    Lista() {
        cabeza = nullptr; // La lista empieza vacía
        tamano = 0;
    }

    // Destructor: ¡ESENCIAL para la memoria dinámica!
    // Se llama automáticamente cuando la lista se destruye.
    ~Lista() {
        // Debemos liberar toda la memoria que pedimos con 'new'
        while (!estaVacia()) {
            eliminarDelInicio(); // Reutilizamos nuestra propia función
        }
    }

    // --- Funciones Propias (Reemplazo de push/pop) ---

    // Esta es tu "push_front" personalizada
    void insertarAlInicio(T dato) {
        // 1. Crear un nuevo nodo en memoria dinámica
        Nodo<T>* nuevo = new Nodo<T>(dato);
        
        // 2. Apuntar el 'siguiente' del nuevo nodo a la 'cabeza' actual
        nuevo->setSiguiente(cabeza);
        
        // 3. Convertir este nuevo nodo en la 'cabeza' de la lista
        cabeza = nuevo;
        
        // 4. Incrementar el tamaño
        tamano++;
    }

    // Esta es tu "pop_front" personalizada
    void eliminarDelInicio() {
        if (!estaVacia()) {
            // 1. Guardar un puntero temporal al nodo que vamos a borrar
            Nodo<T>* nodoAEliminar = cabeza;
            
            // 2. Mover la 'cabeza' al siguiente nodo de la lista
            cabeza = cabeza->getSiguiente();
            
            // 3. ¡Liberar la memoria del nodo!
            delete nodoAEliminar;
            
            // 4. Decrementar el tamaño
            tamano--;
        }
    }

    // --- Funciones Auxiliares ---

    bool estaVacia() {
        return (cabeza == nullptr); // o (tamano == 0)
    }

    int getTamano() {
        return tamano;
    }
    
    // Este método permite al Controlador y la Vista
    // "ver" los nodos para recorrerlos.
    Nodo<T>* getCabeza() {
        return cabeza;
    }
};