#ifndef MENUS_H
#define MENUS_H

#include "listas.h"

void MenuPrincipal(void);
void MenuHabitaciones(void);
void MenuHuespedes(void);
void MenuReservas(void);
void MenuReportes(void);

void GestionarHuespedes(NodoHuesped **inicio, NodoReserva *reservas);
void GestionarHabitaciones(NodoHabitacion **inicio, NodoReserva *reservas);
void GestionarReservas(NodoReserva **reservas, NodoHuesped *huespedes,
                       NodoHabitacion *habitaciones);
void GestionarReportes(NodoHuesped *huespedes, NodoHabitacion *habitaciones,
                       NodoReserva *reservas);
#endif
