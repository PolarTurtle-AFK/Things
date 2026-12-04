#ifndef HUESPEDES_H
#define HUESPEDES_H

#include "listas.h"

void CrearHuesped(NodoHuesped **inicio);
void ModificarHuesped(NodoHuesped **inicio);
void EliminarInactivarHuesped(NodoHuesped **inicio, NodoReserva *reservas);
void ActivarHuesped(NodoHuesped **inicio);



#endif