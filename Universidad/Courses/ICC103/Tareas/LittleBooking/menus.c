#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menus.h"
#include "listas.h"

#include "huespedes.h"
#include "habitaciones.h"
#include "reservas.h"
#include "reportes.h"
#include "archivos.h"
#include "validaciones.h"

// Dibuja un menu dentro de un cuadro.
// Recibe el titulo y el texto de las opciones separadas por saltos de linea.
// void dibujarMenu(char *titulo, char *opciones) {
//     char *borde = "|--------------------------------------|";

//     system("cls");
//     printf("\n%s\n| %-36s |\n%s", borde, titulo, borde);


//     while (*opciones != '\0') {
//         int largo = (int)strcspn(opciones, "\n");
//         printf("\n| %-36.*s |", largo, opciones);
//         // printf("\n%-36.*s", largo, opciones);
//         opciones += largo;

//         if (*opciones == '\n') {
//             opciones++;
//         }
//     }

//     printf("\n%s\n", borde);
// }

void dibujarMenu(char *titulo, char *opciones) {

    system("cls");
    printf("\n- - - %s - - - ", titulo);


    while (*opciones != '\0') {
        int largo = (int)strcspn(opciones, "\n");
        printf("\n%-36.*s", largo, opciones);
        opciones += largo;

        if (*opciones == '\n') {
            opciones++;
        }
    }

    printf("\n");
}


void MenuPrincipal(void) {
    dibujarMenu("MENU PRINCIPAL",
                "1. Huespedes\n2. Habitaciones\n3. Reservas\n4. Reportes\n0. Salir");
}

void MenuHuespedes(void) {
    dibujarMenu("MENU HUESPEDES",
                "1. Crear huesped\n2. Listar huespedes\n3. Modificar huesped\n4. Eliminar / Inactivar huesped\n5. Reactivar huesped\n0. Volver");
}

void MenuHabitaciones(void) {
    dibujarMenu("MENU HABITACIONES",
                "1. Crear habitacion\n2. Listar habitaciones\n3. Modificar habitacion\n4. Eliminar / Inactivar habitacion\n5. Reactivar habitacion\n6. Cambiar disponibilidad\n0. Volver");
}

void MenuReservas(void) {
    dibujarMenu("MENU RESERVAS",
                "1. Crear reserva\n2. Listar reservas\n3. Ver detalle de reserva\n4. Cambiar estado de reserva\n5. Registrar consumo\n6. Anular reserva\n0. Volver");
}

void MenuReportes(void) {
    dibujarMenu("MENU REPORTES",
                "1. Ingresos por dia\n2. Ocupacion por habitacion\n3. Huesped con mas estadias\n4. Historial de un huesped\n0. Volver");
}

// Menu de huespedes
void GestionarHuespedes(NodoHuesped **inicio, NodoReserva *reservas) {
    int op;

    do {
        MenuHuespedes();
        op = leer_opcion(0, 5);

        switch (op) {
            case 1: CrearHuesped(inicio); break;
            case 2: ListarHuespedes(*inicio); break;
            case 3: ModificarHuesped(inicio); break;
            case 4: EliminarInactivarHuesped(inicio, reservas); break;
            case 5: ActivarHuesped(inicio); break;
        }

        if (op > 0) {
            if (!guardarHuespedes(*inicio)) {
                printf("\nError al guardar.\n");
            }
            pausar();
        }
    } while (op > 0);
}

// Menu de habitaciones
void GestionarHabitaciones(NodoHabitacion **inicio, NodoReserva *reservas) {
    int op;

    do {
        MenuHabitaciones();
        op = leer_opcion(0, 6);

        switch (op) {
            case 1: CrearHabitacion(inicio); break;
            case 2: ListarHabitaciones(*inicio); break;
            case 3: ModificarHabitacion(inicio); break;
            case 4: EliminarInactivarHabitacion(inicio, reservas); break;
            case 5: ActivarHabitacion(inicio); break;
            case 6: CambiarDisponibilidad(inicio, reservas); break;
        }

        if (op > 0) {
            if (!guardarHabitaciones(*inicio)) {
                printf("\nError al guardar.\n");
            }
            pausar();
        }
    } while (op > 0);
}

// Menu de reservas
void GestionarReservas(NodoReserva **reservas, NodoHuesped *huespedes,
                       NodoHabitacion *habitaciones) {
    int op;

    do {
        MenuReservas();
        op = leer_opcion(0, 6);

        switch (op) {
            case 1: CrearReserva(reservas, huespedes, habitaciones); break;
            case 2: ListarReservas(*reservas); break;
            case 3: VerDetalleReserva(*reservas, huespedes, habitaciones); break;
            case 4: CambiarEstadoReserva(*reservas, huespedes, habitaciones); break;
            case 5: RegistrarConsumo(*reservas); break;
            case 6: AnularReserva(*reservas, habitaciones); break;
        }

        if (op > 0) {
            if (!guardarReservas(*reservas)) {
                printf("\nError al guardar.\n");
            }
            if (!guardarHabitaciones(habitaciones)) {
                printf("\nError al guardar.\n");
            }
            pausar();
        }
    } while (op > 0);
}

// Menu de reportes
void GestionarReportes(NodoHuesped *huespedes, NodoHabitacion *habitaciones,
                       NodoReserva *reservas) {
    int op;

    do {
        MenuReportes();
        op = leer_opcion(0, 4);

        switch (op) {
            case 1: ReporteIngresos(reservas); break;
            case 2: ReporteOcupacion(habitaciones, reservas); break;
            case 3: ReporteEstadias(huespedes, reservas); break;
            case 4: ReporteHistorial(huespedes, reservas); break;
        }

        if (op > 0) {
            pausar();
        }
    } while (op > 0);
}
