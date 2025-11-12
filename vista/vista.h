// Archivo: vista/Vista.h
// Se encarga de TODO el 'cout' y 'cin' del programa.
// VERSIÓN CON MAPA DE ASIENTOS EN CUADRÍCULA

#pragma once
#include <iostream>
#include <string>
#include "../modelo/estructuras/lista.h" // Necesario para la lista de asientos
#include "../modelo/Asiento.h"         // Necesario para saber qué es un Asiento

using namespace std;

class Vista {
private:
    /**
     * Función de ayuda INTERNA para convertir un string a int.
     * Reemplaza a stoi().
     * @param str El string a convertir.
     * @return El número como int, o -1 si hubo un error.
     */
    static int convertirStringAInt(const string& str) {
        if (str.empty()) {
            return -1; // Opción inválida si no se escribe nada
        }

        int resultado = 0;
        
        for (char c : str) {
            // Usamos la misma validación de ASCII de antes
            if (c < '0' || c > '9') {
                // Si CUALQUIER caracter no es un número, es inválido
                return -1; 
            }
            
            // --- El truco de conversión manual ---
            // 1. Convierte el caracter a dígito (ej: '5' -> 5)
            int digito = c - '0';
            
            // 2. Mueve el resultado un espacio a la izquierda
            //    (ej: 12 -> 120)
            resultado = resultado * 10;
            
            // 3. Suma el nuevo dígito (ej: 120 + 5 = 125)
            resultado = resultado + digito;
        }
        
        return resultado;
    }
    
    // --- ¡¡NUEVA FUNCIÓN DE AYUDA!! ---
    /**
     * Rellena un string con espacios al final
     * para que tenga un ancho fijo.
     * @param s El string original (ej: "[V1]")
     * @param ancho El ancho deseado (ej: 8)
     * @return El string rellenado (ej: "[V1]    ")
     */
    static string rellenarString(string s, int ancho) {
        while (s.length() < ancho) {
            s = s + " "; // Añade espacios al final
        }
        return s;
    }


public:
    /**
     * Imprime el menú principal en la consola.
     */
    static void mostrarMenuPrincipal() {
        cout << "\n=========== SISTEMA DE CINE ============" << endl;
        cout << "1. Registrar Nuevo Cliente" << endl;
        cout << "2. Ver Funciones Disponibles" << endl;
        cout << "3. Realizar Reserva" << endl;
        cout << "4. Ver Reporte de Reservas" << endl;
        cout << "5. Exportar Reservas a JSON" << endl;
        cout << "------------------------------------------" << endl;
        cout << "6. (Admin) Registrar Pelicula" << endl;
        cout << "7. (Admin) Registrar Sala" << endl;
        cout << "8. (Admin) Registrar Funcion" << endl;
        cout << "0. Salir" << endl;
        cout << "==========================================" << endl;
    }

    /**
     * Pide al usuario que ingrese una opción del menú.
     * (Versión sin stoi)
     * @return El número de la opción como un int.
     */
    static int obtenerOpcion() {
        string input;
        cout << "Seleccione una opcion: ";
        getline(cin, input);
        
        // Llamamos a nuestra propia función de conversión
        return convertirStringAInt(input);
    }

    /**
     * Muestra un mensaje simple en la consola.
     * @param mensaje El string a imprimir.
     */
    static void mostrarMensaje(string mensaje) {
        // \n es un "salto de línea" (Enter)
        cout << "\n>> " << mensaje << endl; 
    }
    
    /**
     * Pide al usuario que presione Enter para continuar.
     * Útil para pausar la pantalla.
     */
    static void pausa() {
        cout << "\nPresione Enter para continuar..." << endl;
        string temp;
        getline(cin, temp);
    }

    /**
     * Pide al usuario los datos para un nuevo cliente.
     */
    static void obtenerDatosCliente(string& id, string& nombre, string& apellido) {
        cout << "\n--- Registrar Nuevo Cliente ---" << endl;
        
        cout << "Ingrese ID (cedula): ";
        getline(cin, id);
        
        cout << "Ingrese Nombre: ";
        getline(cin, nombre);
        
        cout << "Ingrese Apellido: ";
        getline(cin, apellido);
    }

    /**
     * Una función genérica para pedir cualquier dato.
     * @param prompt El mensaje a mostrar (ej: "Ingrese ID de la Función")
     * @return El string que el usuario escribió.
     */
    static string obtenerDato(string prompt) {
        string input;
        cout << prompt << ": ";
        getline(cin, input);
        return input;
    }
    
    /**
     * Pide al usuario los datos para una nueva película.
     */
    static void obtenerDatosPelicula(string& titulo, int& duracion) {
        string inputDuracion;
        
        cout << "\n--- Registrar Nueva Pelicula ---" << endl;
        
        cout << "Ingrese Titulo: ";
        getline(cin, titulo);
        
        while (true) {
            cout << "Ingrese Duracion (en minutos): ";
            getline(cin, inputDuracion);
            duracion = convertirStringAInt(inputDuracion);
            
            if (duracion > 0) {
                break;
            } else {
                cout << "Error: La duracion debe ser un numero positivo." << endl;
            }
        }
    }
    
    /**
     * Pide al usuario los datos para una nueva sala.
     */
    static void obtenerDatosSala(int& numSala, int& capVip, int& capGen) {
        string input;
        
        cout << "\n--- Registrar Nueva Sala ---" << endl;
        
        while (true) {
            cout << "Ingrese Numero de la Sala (ej: 1, 2...): ";
            getline(cin, input);
            numSala = convertirStringAInt(input);
            if (numSala > 0) break;
            else cout << "Error: Numero de sala invalido." << endl;
        }
        
        while (true) {
            cout << "Ingrese Cantidad de asientos VIP: ";
            getline(cin, input);
            capVip = convertirStringAInt(input);
            if (capVip >= 0) break;
            else cout << "Error: Cantidad invalida (minimo 0)." << endl;
        }
        
        while (true) {
            cout << "Ingrese Cantidad de asientos Generales: ";
            getline(cin, input);
            capGen = convertirStringAInt(input);
            if (capGen >= 0) break;
            else cout << "Error: Cantidad invalida (minimo 0)." << endl;
        }
    }
    
    /**
     * Pide al usuario los datos para una nueva función.
     */
    static void obtenerDatosFuncion(string& idPeli, int& numSala, string& fecha, string& hora) {
        string input;
        
        cout << "\n--- Registrar Nueva Funcion ---" << endl;
        
        cout << "Ingrese ID de la Pelicula (ej: PELI1): ";
        getline(cin, idPeli);
        
        while (true) {
            cout << "Ingrese Numero de la Sala (ej: 1): ";
            getline(cin, input);
            numSala = convertirStringAInt(input);
            if (numSala > 0) break;
            else cout << "Error: Numero de sala invalido." << endl;
        }
        
        cout << "Ingrese Fecha (ej: 2025-11-10): ";
        getline(cin, fecha);
        
        cout << "Ingrese Hora (ej: 19:30): ";
        getline(cin, hora);
    }
    
    // --- ¡¡FUNCIÓN MODIFICADA!! ---
    /**
     * Muestra el "mapa" de asientos de una sala en forma de cuadrícula.
     * @param listaDeAsientos La lista de asientos de la Sala.
     */
    static void mostrarListaAsientos(Lista<Asiento*>& listaDeAsientos) {
        cout << "\n--- Mapa de Asientos ---" << endl;
        
        Nodo<Asiento*>* actual = listaDeAsientos.getCabeza();
        
        if (actual == nullptr) {
            cout << "Esta sala no tiene asientos registrados." << endl;
            return;
        }
        
        const int ASIENTOS_POR_FILA = 5; // Define el ancho de la cuadrícula
        const int ANCHO_CELDA = 8;       // Define el espacio para cada asiento (ej: "[G10]  ")
        int contadorColumna = 0;
        
        while (actual != nullptr) {
            Asiento* asiento = actual->getDato();
            string display;

            // Creamos un string corto para el asiento
            if (asiento->estaOcupado()) {
                display = "[ X ]";
            } else {
                display = "[" + asiento->getIdAsiento() + "]";
            }
            
            // Imprimimos el asiento, rellenado y SIN salto de línea
            cout << rellenarString(display, ANCHO_CELDA);
            
            contadorColumna++;
            
            // Si llegamos al final de la fila, hacemos un salto de línea
            if (contadorColumna == ASIENTOS_POR_FILA) {
                cout << endl;
                contadorColumna = 0; // Reiniciamos el contador
            }
            
            actual = actual->getSiguiente();
        }
        
        // Si salimos del bucle y la última fila no estaba llena,
        // nos aseguramos de dar un último salto de línea
        if (contadorColumna != 0) {
            cout << endl;
        }
    }
};