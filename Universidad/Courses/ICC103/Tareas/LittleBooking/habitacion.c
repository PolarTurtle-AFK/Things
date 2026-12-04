
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "listas.h"
#include "habitaciones.h"
#include "validaciones.h"

#define HABITACION 'H'


// FUNCION AUXILIAR: BUSCAR HABITACION POR ID
NodoHabitacion *SolicitarHabitacion(NodoHabitacion *inicio) {
    ListarHabitaciones(inicio);

    while (1) {
        char *id = pedirID("ID de la habitacion", HABITACION);

        if (id == NULL) {
            return NULL;
        }

        NodoHabitacion *actual = buscarHabitacion(inicio, id);
        free(id);

        if (actual != NULL) {
            return actual;
        }

        printf("\nHabitacion no encontrada.\n");
    }
}

// FUNCION AUXILIAR: PEDIR UNA TARIFA VALIDA
int pedirTarifa(float *tarifa) {
    while (1) {
        printf("\nIngrese tarifa por noche (X para cancelar): ");
        char *entrada = mi_gets();

        if (entrada == NULL) {
            return 0;
        }

        if (esCancelar(entrada)) {
            free(entrada);
            return 0;
        }

        int valido = convertirMonto(entrada, tarifa);
        free(entrada);

        if (valido) {
            return 1;
        }

        printf("La tarifa debe ser un numero mayor que 0 y menor que 1 millon.\n");
    }
}

// CREAR
void CrearHabitacion(NodoHabitacion **inicio) {

    if (inicio == NULL) {
        printf("Error: lista no disponible.\n");
        return;
    }

    char *entrada;
    Habitacion nuevo = {0};

    printf("\n --- CREAR HABITACION --- ");

    // ID autogenerado.
    if (!nuevoIdHabitacion(*inicio, nuevo.id)) {
        printf("\nNo quedan IDs disponibles.\n");
        return;
    }

    printf("\nID asignado a la habitacion: %s\n", nuevo.id);

    // Seleccionar tipo de habitacion.
    while (1) {

        printf("\nTipo de habitacion");
        printf("\n[1] Sencilla");
        printf("\n[2] Doble");
        printf("\n[3] Suite");
        printf("\nIngrese opcion: ");

        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {

            free(entrada);
            return;
        }

        if (strcmp(entrada, "1") == 0) {
            strcpy(nuevo.tipo, "Sencilla");
            free(entrada);
            break;
        }

        if (strcmp(entrada, "2") == 0) {
            strcpy(nuevo.tipo, "Doble");
            free(entrada);
            break;
        }

        if (strcmp(entrada, "3") == 0) {
            strcpy(nuevo.tipo, "Suite");
            free(entrada);
            break;
        }

        printf("\nOpcion invalida.\n");
        free(entrada);
    }

    // Solicitar y validar tarifa.
    if (!pedirTarifa(&nuevo.tarifaNoche)) {
        return;
    }

    // Inicializar estado de la habitacion.
    nuevo.disponible = 1;
    nuevo.activo = 1;

    // Insertar en la lista.
    insertarHabitacion(inicio, nuevo);

    printf("\nHabitacion creada correctamente.\n");
}


// MODIFICAR
void ModificarHabitacion(NodoHabitacion **inicio) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    printf("\n --- MODIFICAR HABITACION --- ");
    NodoHabitacion *actual = SolicitarHabitacion(*inicio);

    if (actual == NULL) {
        return;
    }

    printf("\nID: %s\nTipo: %s\nTarifa: %.2f\nDisponible: %s\nEstado: %s\n",
           actual->dato.id, actual->dato.tipo, actual->dato.tarifaNoche,
           actual->dato.disponible ? "Si" : "No",
           actual->dato.activo ? "Activa" : "Inactiva");
    printf("\n[1] Modificar tipo\n[2] Modificar tarifa\n[0] Salir\n");

    int opcion = leer_opcion(0, 2);

    if (opcion <= 0) {
        return;
    }

    Habitacion copia = actual->dato;

    if (opcion == 1) {
        printf("\n[1] Sencilla\n[2] Doble\n[3] Suite\n[0] Salir\n");
        int tipo = leer_opcion(0, 3);

        if (tipo <= 0) {
            return;
        }

        strcpy(copia.tipo, tipo == 1 ? "Sencilla" : tipo == 2 ? "Doble" : "Suite");
    } else if (!pedirTarifa(&copia.tarifaNoche)) {
        return;
    }

    if (confirmar("Guardar los cambios?")) {
        actual->dato = copia;
        printf("\nHabitacion modificada correctamente.\n");
    }
}

// ELIMINAR / INACTIVAR
void EliminarInactivarHabitacion(NodoHabitacion **inicio, NodoReserva *reservas) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    printf("\n --- ELIMINAR / INACTIVAR HABITACION ---");
    printf("\n[1] Eliminar\n[2] Inactivar\n[0] Volver\n");

    int opcion = leer_opcion(0, 2);

    if (opcion <= 0) {
        return;
    }

    NodoHabitacion *actual = SolicitarHabitacion(*inicio);

    if (actual == NULL) {
        return;
    }

    if (opcion == 1) {
        if (actual->dato.activo) {
            printf("\nLa habitacion esta activa, desactivela primero.\n");
        } else if (tieneReservas(reservas, actual->dato.id, 1, 0)) {
            printf("\nLa habitacion tiene reservas. No se puede eliminar, solo inactivar.\n");
        } else if (confirmar("Desea eliminar la habitacion?") && eliminarHabitacion(inicio, actual)) {
            printf("\nRegistro eliminado correctamente.\n");
        }
        return;
    }

    if (tieneReservas(reservas, actual->dato.id, 1, 1)) {
        printf("Tiene reservas en curso. No puede inactivarse.\n");
    } else if (!actual->dato.activo) {
        printf("La habitacion ya esta inactiva.\n");
    } else if (confirmar("Desea marcarla como inactiva?")) {
        actual->dato.activo = 0;
        actual->dato.disponible = 0;
        printf("\nHabitacion inactivada correctamente.\n");
    }
}

// REACTIVAR
void ActivarHabitacion(NodoHabitacion **inicio) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    printf("\n --- REACTIVAR HABITACION ---");
    NodoHabitacion *actual = SolicitarHabitacion(*inicio);

    if (actual == NULL) {
        return;
    }

    if (actual->dato.activo) {
        printf("\nLa habitacion ya esta activa.\n");
    } else if (confirmar("Desea reactivar la habitacion?")) {
        actual->dato.activo = 1;
        actual->dato.disponible = 1;
        printf("\nHabitacion reactivada correctamente.\n");
    }
}

// CAMBIAR DISPONIBILIDAD
void CambiarDisponibilidad(NodoHabitacion **inicio, NodoReserva *reservas) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    printf("\n --- CAMBIAR DISPONIBILIDAD ---");
    NodoHabitacion *actual = SolicitarHabitacion(*inicio);

    if (actual == NULL) {
        return;
    }

    if (!actual->dato.activo) {
        printf("\nNo se puede cambiar la disponibilidad de una habitacion inactiva.\n");
    } else if (tieneReservas(reservas, actual->dato.id, 1, 1)) {
        printf("\nLa habitacion tiene una reserva en curso.\n");
    } else if (confirmar("Desea cambiar la disponibilidad?")) {
        actual->dato.disponible = !actual->dato.disponible;
        printf("\nLa habitacion ahora esta %s.\n",
               actual->dato.disponible ? "disponible" : "no disponible");
    }
}
