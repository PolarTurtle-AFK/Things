#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "listas.h"

void insertarHuesped(NodoHuesped **inicio, Huesped huesped) {

    if (inicio == NULL) {
        return;
    }

    NodoHuesped *actual = *inicio;

    // Comprobar IDs duplicados.
    while (actual != NULL) {
        if (strcmp(actual->dato.id, huesped.id) == 0) {
            return;
        }

        actual = actual->siguiente;
    }

    NodoHuesped *nuevo = malloc(sizeof(NodoHuesped));

    if (nuevo == NULL) {
        return;
    }

    nuevo->dato = huesped;

    // Lista vacía.
    if (*inicio == NULL) {
        nuevo->anterior = NULL;
        nuevo->siguiente = NULL;
        *inicio = nuevo;
        return;
    }

    // Insertar antes de la cabeza.
    if (strcmp(huesped.id, (*inicio)->dato.id) < 0) {
        nuevo->anterior = NULL;
        nuevo->siguiente = *inicio;
        (*inicio)->anterior = nuevo;
        *inicio = nuevo;
        return;
    }

    actual = *inicio;

    while (actual->siguiente != NULL &&
           strcmp(actual->siguiente->dato.id, huesped.id) < 0) {
        actual = actual->siguiente;
    }

    nuevo->anterior = actual;
    nuevo->siguiente = actual->siguiente;

    if (actual->siguiente != NULL) {
        actual->siguiente->anterior = nuevo;
    }

    actual->siguiente = nuevo;
}

void insertarHabitacion(NodoHabitacion **inicio, Habitacion habitacion) {

    if (inicio == NULL) {
        return;
    }

    NodoHabitacion *actual = *inicio;

    // Comprobar IDs duplicados.
    while (actual != NULL) {
        if (strcmp(actual->dato.id, habitacion.id) == 0) {
            return;
        }

        actual = actual->siguiente;
    }

    NodoHabitacion *nuevo = malloc(sizeof(NodoHabitacion));

    if (nuevo == NULL) {
        return;
    }

    nuevo->dato = habitacion;

    // Lista vacía.
    if (*inicio == NULL) {
        nuevo->anterior = NULL;
        nuevo->siguiente = NULL;
        *inicio = nuevo;
        return;
    }

    // Insertar antes de la cabeza.
    if (strcmp(habitacion.id, (*inicio)->dato.id) < 0) {
        nuevo->anterior = NULL;
        nuevo->siguiente = *inicio;
        (*inicio)->anterior = nuevo;
        *inicio = nuevo;
        return;
    }

    actual = *inicio;

    while (actual->siguiente != NULL &&
           strcmp(actual->siguiente->dato.id, habitacion.id) < 0) {
        actual = actual->siguiente;
    }

    nuevo->anterior = actual;
    nuevo->siguiente = actual->siguiente;

    if (actual->siguiente != NULL) {
        actual->siguiente->anterior = nuevo;
    }

    actual->siguiente = nuevo;
}

int insertarReserva(NodoReserva **inicio, Reserva reserva) {

    if (inicio == NULL) {
        return 0;
    }

    NodoReserva *actual = *inicio;

    // Comprobar IDs duplicados.
    while (actual != NULL) {
        if (strcmp(actual->dato.idReserva, reserva.idReserva) == 0) {
            return 0;
        }

        actual = actual->siguiente;
    }

    NodoReserva *nuevo = malloc(sizeof(NodoReserva));

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->dato = reserva;

    if (*inicio == NULL) {
        nuevo->anterior = NULL;
        nuevo->siguiente = NULL;
        *inicio = nuevo;
        return 1;
    }

    if (strcmp(reserva.idReserva, (*inicio)->dato.idReserva) < 0) {
        nuevo->anterior = NULL;
        nuevo->siguiente = *inicio;
        (*inicio)->anterior = nuevo;
        *inicio = nuevo;
        return 1;
    }

    actual = *inicio;

    while (actual->siguiente != NULL &&
           strcmp(actual->siguiente->dato.idReserva, reserva.idReserva) < 0) {
        actual = actual->siguiente;
    }

    nuevo->anterior = actual;
    nuevo->siguiente = actual->siguiente;

    if (actual->siguiente != NULL) {
        actual->siguiente->anterior = nuevo;
    }

    actual->siguiente = nuevo;

    return 1;
}
NodoHuesped *buscarHuesped(NodoHuesped *inicio, char *id){
    NodoHuesped *actual = inicio;

    while (actual != NULL) {
        if (strcmp(actual->dato.id, id) == 0) {
            return actual;
        }
        actual = actual->siguiente;
    }

    return NULL;
}

NodoHabitacion *buscarHabitacion(NodoHabitacion *inicio, char *id){
    NodoHabitacion *actual = inicio;

    while (actual != NULL) {
        if (strcmp(actual->dato.id, id) == 0) {
            return actual;
        }
        actual = actual->siguiente;
    }

    return NULL;
}

NodoReserva *buscarReserva(NodoReserva *inicio, char *id) {

    NodoReserva *actual = inicio;

    while (actual != NULL) {

        if (strcmp(actual->dato.idReserva, id) == 0) {
            return actual;
        }

        actual = actual->siguiente;
    }

    return NULL;
}
// Devuelve el nombre de un estado de reserva
char *nombreEstado(int estado) {
    switch (estado) {
        case 0: return "Anulada";
        case 1: return "Reservada";
        case 2: return "Check-in";
        case 3: return "En estadia";
        case 4: return "Check-out";
        case 5: return "Pagada";
        default: return "Desconocido";
    }
}

// Imprime una linea de guiones
void linea(int largo) {
    printf("\n");
    for (int i = 0; i < largo; i++) {
        putchar('-');
    }
}

// Muestra los huespedes con columnas ajustadas
void ListarHuespedes(NodoHuesped *inicio) {
    if (inicio == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    int total = 0;
    int an = (int)strlen("Nombre");

    for (NodoHuesped *a = inicio; a != NULL; a = a->siguiente) {
        if ((int)strlen(a->dato.nombre) > an) {
            an = (int)strlen(a->dato.nombre);
        }
    }
    printf("\n- - - Huespedes - - -");
    linea(an + 33);
    printf("\n%-5s  %-*s  %-14s  %s", "ID", an, "Nombre", "Telefono", "Estado");
    linea(an + 33);

    for (NodoHuesped *a = inicio; a != NULL; a = a->siguiente) {
        printf("\n%-5s  %-*s  %-14s  %s", a->dato.id, an, a->dato.nombre,
               a->dato.telefono, a->dato.activo ? "Activo" : "Inactivo");
        total++;
    }
    linea(an + 33);
    printf("\nTotal: %d huesped(es)\n", total);
}

// Muestra las habitaciones
void ListarHabitaciones(NodoHabitacion *inicio) {
    if (inicio == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    int total = 0;
    printf("\n- - - Habitaciones - - -");
    linea(49);
    printf("\n%-5s  %-8s  %10s  %-12s  %s",
           "ID", "Tipo", "Tarifa", "Disponible", "Estado");
    linea(49);

    for (NodoHabitacion *a = inicio; a != NULL; a = a->siguiente) {
        printf("\n%-5s  %-8s  %10.2f  %-12s  %s", a->dato.id, a->dato.tipo,
               a->dato.tarifaNoche, a->dato.disponible ? "    Si" : "    No",
               a->dato.activo ? "Activa" : "Inactiva");
        total++;
    }
    linea(49);
    printf("\nTotal: %d habitacion(es)\n", total);
}

// Muestra las reservas
void ListarReservas(NodoReserva *inicio) {
    if (inicio == NULL) {
        printf("\nNo hay reservas registradas.\n");
        return;
    }

    int total = 0;
    printf("\n- - - Reservas - - -");
    linea(70);
    printf("\n%-7s  %-7s  %-5s  %-10s  %6s  %12s  %s",
           "Reserva", "Huesped", "Hab.", "Entrada", "Noches", "Total", "Estado");
    linea(70);

    for (NodoReserva *a = inicio; a != NULL; a = a->siguiente) {
        printf("\n%-7s  %-7s  %-5s  %02d/%02d/%04d  %6d  %12.2f  %s",
               a->dato.idReserva, a->dato.idHuesped, a->dato.idHabitacion,
               a->dato.fechaEntrada.dia, a->dato.fechaEntrada.mes,
               a->dato.fechaEntrada.anio, a->dato.noches, a->dato.total,
               nombreEstado(a->dato.estado));
        total++;
    }
    linea(70);
    printf("\nTotal: %d reserva(s)\n", total);
}

// Indica si una reserva tiene asociado el ID de un huesped o habitacion
int tieneReservas(NodoReserva *inicio, char *id,
                  int esHabitacion, int soloEnCurso) {
    for (NodoReserva *a = inicio; a != NULL; a = a->siguiente) {
        char *ref = esHabitacion ? a->dato.idHabitacion : a->dato.idHuesped;

        if (strcmp(ref, id) == 0 &&
            (!soloEnCurso || (a->dato.estado >= 1 && a->dato.estado <= 4))) {
            return 1;
        }
    }

    return 0;
}

// Libera todos los nodos de huespedes
void liberarHuespedes(NodoHuesped **inicio) {
    while (*inicio != NULL) {
        eliminarHuesped(inicio, *inicio);
    }
}

// Libera todos los nodos de habitaciones
void liberarHabitaciones(NodoHabitacion **inicio) {
    while (*inicio != NULL) {
        eliminarHabitacion(inicio, *inicio);
    }
}

// Libera todos los nodos de reservas
void liberarReservas(NodoReserva **inicio) {
    while (*inicio != NULL) {
        NodoReserva *siguiente = (*inicio)->siguiente;
        free(*inicio);
        *inicio = siguiente;
    }
}

int eliminarHuesped(NodoHuesped **inicio, NodoHuesped *actual) {

    if (inicio == NULL || *inicio == NULL || actual == NULL) {
        return 0;
    }

    // Reconectar el nodo anterior.
    if (actual->anterior != NULL) {
        actual->anterior->siguiente = actual->siguiente;
    } else {
        // Si no tiene anterior era la cabeza.
        *inicio = actual->siguiente;
    }

    // Reconectar el nodo siguiente.
    if (actual->siguiente != NULL) {
        actual->siguiente->anterior = actual->anterior;
    }

    // Liberar el nodo eliminado.
    free(actual);
    return 1;
}

// ELIMINAR UN NODO DE LA LISTA
int eliminarHabitacion(NodoHabitacion **inicio, NodoHabitacion *actual){

    if (inicio == NULL || *inicio == NULL || actual == NULL) {
        return 0;
    }

    if (actual->anterior != NULL) {
        actual->anterior->siguiente = actual->siguiente;
    }
    else {
        *inicio = actual->siguiente;
    }

    if (actual->siguiente != NULL) {
        actual->siguiente->anterior = actual->anterior;
    }

    free(actual);

    return 1;
}

// Genera el ID siguiente al mayor; despues de 9999 busca el primer libre.
// Recibe la lista y el destino (6 caracteres). Retorna 1 si pudo, 0 si esta llena.
int nuevoIdHuesped(NodoHuesped *inicio, char *destino) {
    int mayor = 0, libre = 1;

    // La lista esta ordenada: se avanza el primer numero libre y el mayor.
    for (NodoHuesped *a = inicio; a != NULL; a = a->siguiente) {
        mayor = atoi(a->dato.id + 1);

        if (mayor == libre) {
            libre++;
        }
    }

    int numero = mayor < 9999 ? mayor + 1 : libre;

    if (numero > 9999) {
        return 0;
    }

    sprintf(destino, "G%04d", numero);
    return 1;
}

// Genera el ID siguiente al mayor; despues de 9999 busca el primer libre.
// Recibe la lista y el destino (6 caracteres). Retorna 1 si pudo, 0 si esta llena.
int nuevoIdHabitacion(NodoHabitacion *inicio, char *destino) {
    int mayor = 0, libre = 1;

    // La lista esta ordenada: se avanza el primer numero libre y el mayor.
    for (NodoHabitacion *a = inicio; a != NULL; a = a->siguiente) {
        mayor = atoi(a->dato.id + 1);

        if (mayor == libre) {
            libre++;
        }
    }

    int numero = mayor < 9999 ? mayor + 1 : libre;

    if (numero > 9999) {
        return 0;
    }

    sprintf(destino, "H%04d", numero);
    return 1;
}

// Genera el ID siguiente al mayor; despues de 9999 busca el primer libre.
// Recibe la lista y el destino (6 caracteres). Retorna 1 si pudo, 0 si esta llena.
int nuevoIdReserva(NodoReserva *inicio, char *destino) {
    int mayor = 0, libre = 1;

    // La lista esta ordenada: se avanza el primer numero libre y el mayor.
    for (NodoReserva *a = inicio; a != NULL; a = a->siguiente) {
        mayor = atoi(a->dato.idReserva + 1);

        if (mayor == libre) {
            libre++;
        }
    }

    int numero = mayor < 9999 ? mayor + 1 : libre;

    if (numero > 9999) {
        return 0;
    }

    sprintf(destino, "R%04d", numero);
    return 1;
}
