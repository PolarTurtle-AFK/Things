
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huespedes.h"
#include "validaciones.h"

#define HUESPED 'G'

void CrearHuesped(NodoHuesped **inicio) {

    if (inicio == NULL) {
        printf("Error: lista no disponible.\n");
        return;
    }

    char *entrada;
    Huesped nuevo = {0};

    printf("\n --- CREAR HUESPED --- ");
    printf("\n(X) Para salir\n");
    // ID autogenerado.
    if (!nuevoIdHuesped(*inicio, nuevo.id)) {
        printf("\nNo quedan IDs disponibles.\n");
        return;
    }

    printf("\nID asignado al huesped: %s\n", nuevo.id);

    // Solicitar y validar nombre.
    while (1) {
        printf("Ingrese Nombre: ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (esCancelar(entrada)) {
            free(entrada);
            if (confirmar("Desea salir?")) {
                return;
            }
            continue;
        }

        if (!validarNombre(entrada) ||
            strlen(entrada) >= sizeof(nuevo.nombre)) {

            printf("\nNombre invalido o demasiado largo/corto.\n");
            free(entrada);
            continue;
        }

        strcpy(nuevo.nombre, entrada);
        free(entrada);
        break;
    }

    // Solicitar y validar telefono.
    while (1) {
        printf("Ingrese Telefono (000-000-0000): ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {
            free(entrada);
            return;
        }

        if (!validarTelefono(&entrada) ||
            strlen(entrada) >= sizeof(nuevo.telefono)) {

            printf("\nTelefono invalido. Formato esperado: 000-000-0000.\n");
            free(entrada);
            continue;
        }

        strcpy(nuevo.telefono, entrada);
        free(entrada);
        break;
    }

    nuevo.activo = 1;

    insertarHuesped(inicio, nuevo);

    printf("\nHuesped creado correctamente.\n");
}


// Busca un huesped a partir del ID que digite el usuario
NodoHuesped *solicitarHuesped(NodoHuesped *inicio) {
    ListarHuespedes(inicio);

    while (1) {
        char *id = pedirID("ID del huesped", HUESPED);

        if (id == NULL) {
            return NULL;
        }

        NodoHuesped *actual = buscarHuesped(inicio, id);
        free(id);

        if (actual != NULL) {
            return actual;
        }

        printf("\nHuesped no encontrado.\n");
    }
}

void ModificarHuesped(NodoHuesped **inicio) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    printf("\n --- MODIFICAR HUESPED --- ");
    NodoHuesped *actual = solicitarHuesped(*inicio);

    if (actual == NULL) {
        return;
    }

    printf("\nID: %s\nNombre: %s\nTelefono: %s\nEstado: %s\n",
           actual->dato.id, actual->dato.nombre, actual->dato.telefono,
           actual->dato.activo ? "Activo" : "Inactivo");
    printf("\n[1] Modificar nombre\n[2] Modificar telefono\n[0] Salir\n");

    int opcion = leer_opcion(0, 2);

    if (opcion <= 0) {
        return;
    }

    Huesped copia = actual->dato;

    while (1) {
        printf("\nNuevo %s (X para cancelar): ",
               opcion == 1 ? "nombre" : "telefono");
        char *entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (esCancelar(entrada)) {
            free(entrada);
            return;
        }

        if (opcion == 1 && validarNombre(entrada) &&
            strlen(entrada) < sizeof(copia.nombre)) {
            strcpy(copia.nombre, entrada);
            free(entrada);
            break;
        }

        if (opcion == 2 && validarTelefono(&entrada)) {
            strcpy(copia.telefono, entrada);
            free(entrada);
            break;
        }

        printf("\nValor invalido.\n");
        free(entrada);
    }

    if (confirmar("Guardar los cambios?")) {
        actual->dato = copia;
        printf("\nHuesped modificado correctamente.\n");
    }
}

void EliminarInactivarHuesped(NodoHuesped **inicio, NodoReserva *reservas) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    printf("\n --- ELIMINAR / INACTIVAR HUESPED ---");
    printf("\n[1] Eliminar\n[2] Inactivar\n[0] Volver\n");

    int opcion = leer_opcion(0, 2);

    if (opcion <= 0) {
        return;
    }

    NodoHuesped *actual = solicitarHuesped(*inicio);

    if (actual == NULL) {
        return;
    }

    if (opcion == 1) {
        if (actual->dato.activo) {
            printf("\nEl huesped esta activo, desactivelo primero.\n");
        } else if (tieneReservas(reservas, actual->dato.id, 0, 0)) {
            printf("\nEl huesped tiene reservas. No se puede eliminar, solo inactivar.\n");
        } else if (confirmar("Desea eliminar el huesped?") && eliminarHuesped(inicio, actual)) {
            printf("\nRegistro eliminado correctamente.\n");
        }
        return;
    }

    if (tieneReservas(reservas, actual->dato.id, 0, 1)) {
        printf("Tiene reservas en curso. No puede inactivarse.\n");
    } else if (!actual->dato.activo) {
        printf("El huesped ya esta inactivo.\n");
    } else if (confirmar("Desea marcarlo como inactivo?")) {
        actual->dato.activo = 0;
        printf("\nHuesped inactivado correctamente.\n");
    }
}

void ActivarHuesped(NodoHuesped **inicio) {
    if (inicio == NULL || *inicio == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    printf("\n --- REACTIVAR HUESPED ---");
    NodoHuesped *actual = solicitarHuesped(*inicio);

    if (actual == NULL) {
        return;
    }

    if (actual->dato.activo) {
        printf("\nEl huesped ya estaba activo.\n");
    } else if (confirmar("Desea reactivar al huesped?")) {
        actual->dato.activo = 1;
        printf("\nHuesped reactivado correctamente.\n");
    }
}
