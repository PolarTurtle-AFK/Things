#include <stdio.h>
#include "archivos.h"

// Carga los huespedes desde huespedes.dat
void cargarHuespedes(NodoHuesped **inicio) {
    FILE *f = fopen("huespedes.dat", "rb");
    Huesped dato;

    if (f == NULL) {
        return;
    }

    while (fread(&dato, sizeof(Huesped), 1, f) == 1) {
        insertarHuesped(inicio, dato);
    }

    fclose(f);
}

// Carga las habitaciones desde habitaciones.dat
void cargarHabitaciones(NodoHabitacion **inicio) {
    FILE *f = fopen("habitaciones.dat", "rb");
    Habitacion dato;

    if (f == NULL) {
        return;
    }

    while (fread(&dato, sizeof(Habitacion), 1, f) == 1) {
        insertarHabitacion(inicio, dato);
    }

    fclose(f);
}

// Carga las reservas desde reservas.dat
void cargarReservas(NodoReserva **inicio) {
    FILE *f = fopen("reservas.dat", "rb");
    Reserva dato;

    if (f == NULL) {
        return;
    }

    while (fread(&dato, sizeof(Reserva), 1, f) == 1) {
        insertarReserva(inicio, dato);
    }

    fclose(f);
}

// Guarda los huespedes; retorna 1 si todo se escribio
int guardarHuespedes(NodoHuesped *actual) {
    FILE *f = fopen("huespedes.dat", "wb");
    int ok = 1;

    if (f == NULL) {
        return 0;
    }

    for (; actual != NULL; actual = actual->siguiente) {
        ok &= fwrite(&actual->dato, sizeof(Huesped), 1, f) == 1;
    }

    return (fclose(f) == 0) && ok;
}

// Guarda las habitaciones; retorna 1 si todo se escribio
int guardarHabitaciones(NodoHabitacion *actual) {
    FILE *f = fopen("habitaciones.dat", "wb");
    int ok = 1;

    if (f == NULL) {
        return 0;
    }

    for (; actual != NULL; actual = actual->siguiente) {
        ok &= fwrite(&actual->dato, sizeof(Habitacion), 1, f) == 1;
    }

    return (fclose(f) == 0) && ok;
}

// Guarda las reservas; retorna 1 si todo se escribio
int guardarReservas(NodoReserva *actual) {
    FILE *f = fopen("reservas.dat", "wb");
    int ok = 1;

    if (f == NULL) {
        return 0;
    }

    for (; actual != NULL; actual = actual->siguiente) {
        ok &= fwrite(&actual->dato, sizeof(Reserva), 1, f) == 1;
    }

    return (fclose(f) == 0) && ok;
}

// Carga las tres listas
void cargarDatos(NodoHuesped **huespedes, NodoHabitacion **habitaciones,
                 NodoReserva **reservas) {
    cargarHuespedes(huespedes);
    cargarHabitaciones(habitaciones);
    cargarReservas(reservas);
}

// Guarda las tres listas; retorna 1 si no hubo errores
int guardarDatos(NodoHuesped *huespedes, NodoHabitacion *habitaciones,
                 NodoReserva *reservas) {
    int a = guardarHuespedes(huespedes);
    int b = guardarHabitaciones(habitaciones);
    int c = guardarReservas(reservas);

    return a && b && c;
}
