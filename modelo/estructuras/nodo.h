// Archivo: modelo/estructuras/Nodo.h

#pragma once // Evita que el archivo se incluya múltiples veces

// Usamos plantillas (templates) para que nuestro Nodo
// pueda guardar CUALQUIER tipo de dato (int, string, Cliente*, Reserva*, etc.)
template <typename T>
class Nodo {
private:
    T dato; // El dato que queremos guardar
    Nodo<T>* siguiente; // Puntero al siguiente nodo en la lista

public:
    // Constructor: Se llama al crear un nuevo nodo
    // Usa memoria dinámica con 'new Nodo<T>(dato)'
    Nodo(T d) {
        dato = d;
        siguiente = nullptr; // 'nullptr' es el nulo seguro en C++
    }

    // --- Métodos "Get" (Obtener) ---
    T getDato() {
        return dato;
    }

    Nodo<T>* getSiguiente() {
        return siguiente;
    }

    // --- Métodos "Set" (Establecer) ---
    void setSiguiente(Nodo<T>* s) {
        siguiente = s;
    }
};