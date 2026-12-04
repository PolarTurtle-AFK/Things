
#ifndef RESERVAS_H
#define RESERVAS_H

#include "listas.h"

void CrearReserva(
    NodoReserva **reservas,
    NodoHuesped *huespedes,
    NodoHabitacion *habitaciones
);
void CambiarEstadoReserva(NodoReserva *reservas, NodoHuesped *huespedes, NodoHabitacion *habitaciones);
void AnularReserva(NodoReserva *reservas, NodoHabitacion *habitaciones);

void VerDetalleReserva(NodoReserva *reservas, NodoHuesped *huespedes, NodoHabitacion *habitaciones);
void RegistrarConsumo(NodoReserva *reservas);
#endif
