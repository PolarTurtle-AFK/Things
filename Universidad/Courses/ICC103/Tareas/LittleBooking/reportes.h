#ifndef REPORTES_H
#define REPORTES_H

#include "listas.h"

void ResumenInicial(NodoHuesped *h, NodoHabitacion *hab, NodoReserva *r);
void ReporteIngresos(NodoReserva *reservas);
void ReporteOcupacion(NodoHabitacion *habitaciones, NodoReserva *reservas);
void ReporteEstadias(NodoHuesped *huespedes, NodoReserva *reservas);
void ReporteHistorial(NodoHuesped *huespedes, NodoReserva *reservas);

#endif
