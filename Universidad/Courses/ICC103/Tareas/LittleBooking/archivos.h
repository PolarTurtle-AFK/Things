#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "listas.h"

void cargarDatos(NodoHuesped **huespedes, NodoHabitacion **habitaciones,
                 NodoReserva **reservas);
int guardarHuespedes(NodoHuesped *actual);
int guardarHabitaciones(NodoHabitacion *actual);
int guardarReservas(NodoReserva *actual);
int guardarDatos(NodoHuesped *huespedes, NodoHabitacion *habitaciones,
                 NodoReserva *reservas);

#endif
