#ifndef LISTAS_H
#define LISTAS_H

#include "estructuras.h"

typedef struct NodoHuesped{
    Huesped dato;
    struct NodoHuesped *anterior;
    struct NodoHuesped *siguiente;
}NodoHuesped;

typedef struct NodoHabitacion{
    Habitacion dato;
    struct NodoHabitacion *anterior;
    struct NodoHabitacion *siguiente;
}NodoHabitacion;

typedef struct NodoReserva{
    Reserva dato;
    struct NodoReserva *anterior;
    struct NodoReserva *siguiente;
}NodoReserva;

void insertarHuesped(NodoHuesped **inicio, Huesped huesped);
void insertarHabitacion(NodoHabitacion **inicio, Habitacion habitacion);
int insertarReserva(NodoReserva **inicio, Reserva reserva);

NodoHuesped *buscarHuesped(NodoHuesped *inicio, char *id);
NodoHabitacion *buscarHabitacion(NodoHabitacion *inicio, char *id);
NodoReserva *buscarReserva(NodoReserva *inicio, char *id);

void ListarHuespedes(NodoHuesped *inicio);
void ListarHabitaciones(NodoHabitacion *inicio);
void ListarReservas(NodoReserva *inicio);

int nuevoIdHuesped(NodoHuesped *inicio, char *destino);
int nuevoIdHabitacion(NodoHabitacion *inicio, char *destino);
int nuevoIdReserva(NodoReserva *inicio, char *destino);
char *nombreEstado(int estado);
void linea(int largo);
int tieneReservas(NodoReserva *inicio, char *id,
                  int esHabitacion, int soloEnCurso);
void liberarHuespedes(NodoHuesped **inicio);
void liberarHabitaciones(NodoHabitacion **inicio);
void liberarReservas(NodoReserva **inicio);

int eliminarHuesped(NodoHuesped **inicio, NodoHuesped *actual);
int eliminarHabitacion(NodoHabitacion **inicio, NodoHabitacion *actual);



#endif
