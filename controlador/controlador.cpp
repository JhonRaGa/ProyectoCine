// Archivo: controlador/Controlador.cpp
// Implementación de las funciones de la clase Controlador.

#include "Controlador.h" // Incluimos el "plano"
#include "../vista/Vista.h" // ¡INCLUIMOS LA VISTA!
#include <string>     // Para std::to_string
#include <fstream>    // ¡¡NUEVA LIBRERÍA!! Para escribir archivos (JSON)

using namespace std;

// --- IMPLEMENTACIÓN DEL BUCLE PRINCIPAL ---

void Controlador::iniciar() {
    bool corriendo = true;

    while (corriendo) {
        Vista::mostrarMenuPrincipal();
        int opcion = Vista::obtenerOpcion();
        
        switch (opcion) {
            case 1:
                manejarRegistroCliente();
                break;
            case 2:
                manejarVerFunciones();
                break;
            case 3:
                manejarRealizarReserva();
                break;
            case 4:
                manejarVerReporte(); // <-- ¡Ahora sí funcionará!
                break;
            case 5:
                manejarExportarJson(); // <-- ¡Ahora sí funcionará!
                break;
            case 6:
                manejarRegistroPelicula(); 
                break;
            case 7:
                manejarRegistroSala(); 
                break;
            case 8:
                manejarRegistroFuncion(); 
                break;
            case 0:
                corriendo = false;
                break;
            default:
                Vista::mostrarMensaje("Opcion invalida. Intente de nuevo.");
                break;
        }
        
        if (opcion != 0) {
            Vista::pausa(); 
        }
    }
    
    Vista::mostrarMensaje("Gracias por usar el sistema. Adios.");
}

// --- IMPLEMENTACIÓN DE MÉTODOS PRIVADOS ---

void Controlador::manejarRegistroCliente() {
    string id, nombre, apellido;
    Vista::obtenerDatosCliente(id, nombre, apellido);
    
    if (!validarCedulaEcuatoriana(id)) {
        Vista::mostrarMensaje("Error: Cedula invalida.");
        return; 
    }
    if (!esSoloLetras(nombre) || !esSoloLetras(apellido)) {
        Vista::mostrarMensaje("Error: Nombre o apellido invalidos (solo letras y espacios).");
        return;
    }
    
    Cliente* nuevoCliente = new Cliente(id, nombre, apellido);
    listaClientes.insertarAlInicio(nuevoCliente);
    
    Vista::mostrarMensaje("¡Cliente registrado con exito!");
    Vista::mostrarMensaje(nuevoCliente->toString());
}

void Controlador::manejarRegistroPelicula() {
    string titulo;
    int duracion;
    
    Vista::obtenerDatosPelicula(titulo, duracion);
    
    contadorPeliculas++; 
    string id = "PELI" + std::to_string(contadorPeliculas);

    Pelicula* nuevaPelicula = new Pelicula(id, titulo, duracion);
    listaPeliculas.insertarAlInicio(nuevaPelicula);
    
    Vista::mostrarMensaje("¡Pelicula registrada con exito!");
    Vista::mostrarMensaje(nuevaPelicula->toString());
}

void Controlador::manejarRegistroSala() {
    int numSala, capVip, capGen;
    Vista::obtenerDatosSala(numSala, capVip, capGen);
    
    Sala* nuevaSala = new Sala(numSala);
    
    for (int i = 1; i <= capVip; i++) {
        string idAsiento = "V" + std::to_string(i);
        nuevaSala->agregarAsiento(idAsiento, "VIP");
    }
    for (int i = 1; i <= capGen; i++) {
        string idAsiento = "G" + std::to_string(i);
        nuevaSala->agregarAsiento(idAsiento, "General");
    }
    
    listaSalas.insertarAlInicio(nuevaSala);
    
    Vista::mostrarMensaje("¡Sala registrada con exito!");
    Vista::mostrarMensaje("Sala " + std::to_string(numSala) + " creada con " + std::to_string(capVip) + " asientos VIP y " + std::to_string(capGen) + " asientos Generales.");
}

void Controlador::manejarRegistroFuncion() {
    string idPeli, fecha, hora;
    int numSala;
    
    Vista::obtenerDatosFuncion(idPeli, numSala, fecha, hora);
    
    Pelicula* peliEncontrada = buscarPeliculaPorId(idPeli);
    Sala* salaEncontrada = buscarSalaPorNumero(numSala);
    
    if (peliEncontrada == nullptr) {
        Vista::mostrarMensaje("Error: Pelicula con ID '" + idPeli + "' no encontrada.");
        return;
    }
    if (salaEncontrada == nullptr) {
        Vista::mostrarMensaje("Error: Sala numero '" + std::to_string(numSala) + "' no encontrada.");
        return;
    }
    
    contadorFunciones++;
    string idFuncion = "FUNC" + std::to_string(contadorFunciones);
    
    Funcion* nuevaFuncion = new Funcion(idFuncion, fecha, hora, peliEncontrada, salaEncontrada);
    listaFunciones.insertarAlInicio(nuevaFuncion);
    
    Vista::mostrarMensaje("¡Funcion registrada con exito!");
    Vista::mostrarMensaje(nuevaFuncion->toString());
}


void Controlador::manejarVerFunciones() {
    Vista::mostrarMensaje("\n--- Funciones Disponibles ---");
    
    if (listaFunciones.estaVacia()) {
        Vista::mostrarMensaje("No hay funciones registradas en el sistema.");
        return;
    }
    
    Nodo<Funcion*>* actual = listaFunciones.getCabeza();
    while (actual != nullptr) {
        Funcion* func = actual->getDato();
        Vista::mostrarMensaje(func->toString());
        Vista::mostrarMensaje("------------------------------------"); 
        actual = actual->getSiguiente();
    }
}

void Controlador::manejarRealizarReserva() {
    Vista::mostrarMensaje("\n--- Realizar Nueva Reserva ---");
    
    // 1. Pedir y validar Cliente (SOLO UNA VEZ)
    string idCliente = Vista::obtenerDato("Ingrese su ID de Cliente (cedula)");
    Cliente* cliente = buscarClientePorId(idCliente);
    if (cliente == nullptr) {
        Vista::mostrarMensaje("Error: Cliente no encontrado.");
        return;
    }
    
    // 2. Pedir y validar Función (SOLO UNA VEZ)
    string idFuncion = Vista::obtenerDato("Ingrese el ID de la Funcion (ej: FUNC1)");
    Funcion* funcion = buscarFuncionPorId(idFuncion);
    if (funcion == nullptr) {
        Vista::mostrarMensaje("Error: Funcion no encontrada.");
        return;
    }
    
    // Obtenemos la sala de esa función
    Sala* sala = funcion->getSala();
    
    // --- INICIA BUCLE DE SELECCIÓN DE ASIENTOS ---
    bool seleccionando = true;
    while (seleccionando) {
        
        // 3. Mostrar el "mapa" de asientos (CADA VEZ)
        Vista::mostrarListaAsientos(sala->getListaDeAsientos());
        
        // 4. Pedir Asiento o 'listo'
        string idAsiento = Vista::obtenerDato("\nSeleccione ID de asiento (ej: V1) o escriba 'listo' para terminar");
        
        if (idAsiento == "listo" || idAsiento == "LISTO") {
            seleccionando = false; // Salimos del bucle
            continue; // Saltamos al final del bucle
        }
        
        // 5. Validar Asiento
        Asiento* asiento = buscarAsientoPorId(sala, idAsiento);
        if (asiento == nullptr) {
            Vista::mostrarMensaje("Error: Asiento '" + idAsiento + "' no existe en esta sala.");
            continue; // Volvemos a mostrar el mapa y a preguntar
        }
        
        // 6. ¡Verificar si el asiento está libre!
        if (asiento->estaOcupado()) {
            Vista::mostrarMensaje("Error: El asiento '" + idAsiento + "' ya esta ocupado.");
            continue; // Volvemos a mostrar el mapa y a preguntar
        }
        
        // 7. ¡Asiento válido! Lo reservamos
        asiento->ocupar(); 
        
        contadorReservas++;
        string idReserva = "RES" + std::to_string(contadorReservas);
        
        Reserva* nuevaReserva = new Reserva(idReserva, cliente, funcion, asiento);
        listaReservas.insertarAlInicio(nuevaReserva);
        
        // 8. Confirmamos este asiento y el bucle se repite
        Vista::mostrarMensaje("Asiento " + idAsiento + " reservado exitosamente!");
        Vista::mostrarMensaje(nuevaReserva->toStringParaReporte());
    }
    
    Vista::mostrarMensaje("\nReserva finalizada. Gracias por su compra.");
}


// --- ¡¡IMPLEMENTACIÓN CORREGIDA!! ---
void Controlador::manejarVerReporte() {
    Vista::mostrarMensaje("\n--- Reporte de Reservas ---");
    
    if (listaReservas.estaVacia()) {
        Vista::mostrarMensaje("No hay reservas registradas en el sistema.");
        return;
    }
    
    // Recorremos la lista de reservas
    Nodo<Reserva*>* actual = listaReservas.getCabeza();
    while (actual != nullptr) {
        Reserva* r = actual->getDato();
        
        // Usamos la función que ya habíamos preparado en Reserva.h
        Vista::mostrarMensaje(r->toStringParaReporte());
        Vista::mostrarMensaje("--------------------------------------------------");
        
        actual = actual->getSiguiente();
    }
}

// --- ¡¡IMPLEMENTACIÓN CORREGIDA!! ---
void Controlador::manejarExportarJson() {
    Vista::mostrarMensaje("\n--- Exportando Reservas a JSON ---");

    // 1. Abrir (crear) el archivo de salida
    //    'ofstream' significa 'output file stream'
    ofstream archivo("reporte_reservas.json");

    // 2. Verificar si el archivo se pudo abrir
    if (!archivo.is_open()) {
        Vista::mostrarMensaje("Error fatal: No se pudo crear el archivo 'reporte_reservas.json'.");
        return;
    }

    // 3. Escribir el inicio del arreglo JSON
    archivo << "[" << endl;

    // 4. Recorrer la lista de reservas
    Nodo<Reserva*>* actual = listaReservas.getCabeza();
    while (actual != nullptr) {
        Reserva* r = actual->getDato();

        // 5. Escribir cada reserva como un objeto JSON
        //    (Las comillas " deben escaparse con \")
        archivo << "  {" << endl;
        archivo << "    \"idReserva\": \"" << r->getIdReserva() << "\"," << endl;
        archivo << "    \"idCliente\": \"" << r->getCliente()->getIdCliente() << "\"," << endl;
        archivo << "    \"clienteNombre\": \"" << r->getCliente()->getNombre() << " " << r->getCliente()->getApellido() << "\"," << endl;
        archivo << "    \"idFuncion\": \"" << r->getFuncion()->getIdFuncion() << "\"," << endl;
        archivo << "    \"pelicula\": \"" << r->getFuncion()->getPelicula()->getTitulo() << "\"," << endl;
        archivo << "    \"fecha\": \"" << r->getFuncion()->getFecha() << "\"," << endl;
        archivo << "    \"hora\": \"" << r->getFuncion()->getHora() << "\"," << endl;
        archivo << "    \"sala\": " << r->getFuncion()->getSala()->getNumeroSala() << "," << endl;
        archivo << "    \"asiento\": \"" << r->getAsiento()->getIdAsiento() << "\"," << endl;
        archivo << "    \"tipoEntrada\": \"" << r->getAsiento()->getTipo() << "\"" << endl;
        archivo << "  }";

        // 6. Manejar la coma (,) entre objetos
        //    Si hay un nodo siguiente, ponemos una coma.
        //    Si es el último, no.
        if (actual->getSiguiente() != nullptr) {
            archivo << "," << endl;
        } else {
            archivo << endl;
        }

        actual = actual->getSiguiente();
    }

    // 7. Escribir el final del arreglo JSON
    archivo << "]" << endl;

    // 8. Cerrar el archivo
    archivo.close();

    Vista::mostrarMensaje("¡Exito! Se ha guardado el archivo 'reporte_reservas.json' en la carpeta del proyecto.");
}


// --- FUNCIONES DE BÚSQUEDA ---
// (No cambian)

Pelicula* Controlador::buscarPeliculaPorId(string id) {
    Nodo<Pelicula*>* actual = listaPeliculas.getCabeza();
    while (actual != nullptr) {
        Pelicula* peli = actual->getDato();
        if (peli->getIdPelicula() == id) {
            return peli; 
        }
        actual = actual->getSiguiente();
    }
    return nullptr; 
}

Sala* Controlador::buscarSalaPorNumero(int num) {
    Nodo<Sala*>* actual = listaSalas.getCabeza();
    while (actual != nullptr) {
        Sala* sala = actual->getDato();
        if (sala->getNumeroSala() == num) {
            return sala; 
        }
        actual = actual->getSiguiente();
    }
    return nullptr; 
}

Cliente* Controlador::buscarClientePorId(string id) {
    Nodo<Cliente*>* actual = listaClientes.getCabeza();
    while (actual != nullptr) {
        Cliente* c = actual->getDato();
        if (c->getIdCliente() == id) {
            return c; // ¡Encontrado!
        }
        actual = actual->getSiguiente();
    }
    return nullptr; // No se encontró
}

Funcion* Controlador::buscarFuncionPorId(string id) {
    Nodo<Funcion*>* actual = listaFunciones.getCabeza();
    while (actual != nullptr) {
        Funcion* f = actual->getDato();
        if (f->getIdFuncion() == id) {
            return f; // ¡Encontrado!
        }
        actual = actual->getSiguiente();
    }
    return nullptr; // No se encontró
}

Asiento* Controlador::buscarAsientoPorId(Sala* sala, string id) {
    Lista<Asiento*>& listaAsientos = sala->getListaDeAsientos();
    Nodo<Asiento*>* actual = listaAsientos.getCabeza();
    while (actual != nullptr) {
        Asiento* a = actual->getDato();
        if (a->getIdAsiento() == id) {
            return a; // ¡Encontrado!
        }
        actual = actual->getSiguiente();
    }
    return nullptr; // No se encontró
}


// --- IMPLEMENTACIÓN DE VALIDACIONES PRIVADAS ---
// (No cambian)

bool Controlador::esSoloNumeros(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool Controlador::esSoloLetras(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        bool esMinuscula = (c >= 'a' && c <= 'z');
        bool esMayuscula = (c >= 'A' && c <= 'Z');
        bool esEspacio = (c == ' ');
        if (!esMinuscula && !esMayuscula && !esEspacio) {
            return false;
        }
    }
    return true;
}

bool Controlador::validarCedulaEcuatoriana(const string& cedula) {
    if (cedula.length() != 10 || !esSoloNumeros(cedula)) {
        return false; 
    }
    int tercerDigito = cedula[2] - '0';
    if (tercerDigito < 0 || tercerDigito > 5) {
        return false;
    }
    int total = 0;
    for (int i = 0; i < 9; i++) {
        int digito = cedula[i] - '0';
        if (i % 2 == 0) {
            int producto = digito * 2;
            if (producto > 9) producto -= 9;
            total += producto;
        } else {
            total += digito;
        }
    }
    int digitoVerificador = (total % 10 != 0) ? 10 - (total % 10) : 0;
    return (digitoVerificador == (cedula[9] - '0'));
}