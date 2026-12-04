#ifndef HABITACIONES_H
#define HABITACIONES_H

#include "listas.h"

NodoHabitacion *SolicitarHabitacion(NodoHabitacion *inicio);
//CREAR
void CrearHabitacion(NodoHabitacion **inicio);
//MODIFICAR
void ModificarHabitacion(NodoHabitacion **inicio);
//ELIMINAR/INACTIVAR
void EliminarInactivarHabitacion(NodoHabitacion **inicio, NodoReserva *reservas);
//REACTIVAR
void ActivarHabitacion(NodoHabitacion **inicio);
//CAMBIAR DISPONIBILIDAD
void CambiarDisponibilidad(NodoHabitacion **inicio, NodoReserva *reservas);




#endif