#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reportes.h"
#include "validaciones.h"

// Convierte una fecha en un numero AAAAMMDD para poder compararla
int claveFecha(Fecha f) {
    return f.anio * 10000 + f.mes * 100 + f.dia;
}

// Ingresos de reservas pagadas, agrupados y ordenados por fecha
void ReporteIngresos(NodoReserva *reservas) {
    int anterior = 0;
    double general = 0.0f;

    printf("\n--- Ingresos por Dia (reservas pagadas) ---");
    printf("\n%-10s  %14s", "Fecha", "Total");
    linea(26);

    while (1) {
        int menor = 0;
        float total = 0.0f;
        Fecha fecha = {0};

        // Buscar la siguiente fecha despues de la anterior.
        for (NodoReserva *a = reservas; a != NULL; a = a->siguiente) {
            int clave = claveFecha(a->dato.fechaEntrada);

            if (a->dato.estado == 5 && clave > anterior &&
                (menor == 0 || clave < menor)) {
                menor = clave;
                fecha = a->dato.fechaEntrada;
            }
        }

        if (menor == 0) {
            break;
        }

        for (NodoReserva *a = reservas; a != NULL; a = a->siguiente) {
            if (a->dato.estado == 5 && claveFecha(a->dato.fechaEntrada) == menor) {
                total += a->dato.total;
            }
        }

        printf("\n%02d/%02d/%04d  %14.2f", fecha.dia, fecha.mes, fecha.anio, total);
        general += total;
        anterior = menor;
    }

    if (anterior == 0) {
        printf("\nNo hay reservas pagadas.");
    }
    linea(26);

    printf("\nTotal general: RD$ %.2f\n", general);
}

// Cantidad de reservas no anuladas y noches de cada habitacion
void ReporteOcupacion(NodoHabitacion *habitaciones, NodoReserva *reservas) {
    printf("\n--- Ocupacion por Habitacion ---");

    if (habitaciones == NULL) {
        printf("\nNo hay habitaciones registradas.\n");
        return;
    }

    printf("\n%-5s  %-8s  %8s  %6s", "ID", "Tipo", "Reservas", "Noches");
    linea(33);

    for (NodoHabitacion *h = habitaciones; h != NULL; h = h->siguiente) {
        int cantidad = 0, noches = 0;

        for (NodoReserva *r = reservas; r != NULL; r = r->siguiente) {
            if (r->dato.estado != 0 &&
                strcmp(r->dato.idHabitacion, h->dato.id) == 0) {
                cantidad++;
                noches += r->dato.noches;
            }
        }

        printf("\n%-5s  %-8s  %8d  %6d", h->dato.id, h->dato.tipo, cantidad, noches);
    }
    linea(33);

    printf("\n");
}

// Cuenta las reservas pagadas de un huesped
int contarEstadias(NodoReserva *reservas, char *id) {
    int n = 0;

    for (; reservas != NULL; reservas = reservas->siguiente) {
        if (reservas->dato.estado == 5 &&
            strcmp(reservas->dato.idHuesped, id) == 0) {
            n++;
        }
    }

    return n;
}

// Estadias de todos los huespedes e indica el o los mayores
void ReporteEstadias(NodoHuesped *huespedes, NodoReserva *reservas) {
    int mayor = 0;
    int an = (int)strlen("Huesped");

    printf("\n--- Huesped con mas Estadias ---");

    if (huespedes == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    for (NodoHuesped *h = huespedes; h != NULL; h = h->siguiente) {
        int n = contarEstadias(reservas, h->dato.id);

        if (n > mayor) {
            mayor = n;
        }

        if ((int)strlen(h->dato.nombre) > an) {
            an = (int)strlen(h->dato.nombre);
        }
    }

    printf("\n%-*s  %8s", an, "Huesped", "Estadias");
    linea(an + 10);

    for (NodoHuesped *h = huespedes; h != NULL; h = h->siguiente) {
        printf("\n%-*s  %8d", an, h->dato.nombre,
               contarEstadias(reservas, h->dato.id));
    }

    if (mayor == 0) {
        printf("\nAun no hay estadias completadas.\n");
        return;
    }
    linea(an + 10);

    printf("\nHuesped(es) con mas estadias (%d):", mayor);

    for (NodoHuesped *h = huespedes; h != NULL; h = h->siguiente) {
        if (contarEstadias(reservas, h->dato.id) == mayor) {
            printf("\n  %s", h->dato.nombre);
        }
    }

    printf("\n");
}

// Todas las reservas de un huesped y el total pagado
void ReporteHistorial(NodoHuesped *huespedes, NodoReserva *reservas) {
    NodoHuesped *h = NULL;

    printf("\n--- Historial de un Huesped ---");

    if (huespedes == NULL) {
        printf("\nNo hay huespedes registrados.\n");
        return;
    }

    ListarHuespedes(huespedes);

    while (h == NULL) {
        char *id = pedirID("ID del huesped", 'G');

        if (id == NULL) {
            return;
        }

        h = buscarHuesped(huespedes, id);
        free(id);

        if (h == NULL) {
            printf("El huesped no existe.\n");
        }
    }

    int cantidad = 0;
    float pagado = 0.0f;

    printf("\nHuesped: %s", h->dato.nombre);
    printf("\n%-7s  %-5s  %-10s  %6s  %12s  %s",
           "Reserva", "Hab.", "Entrada", "Noches", "Total", "Estado");
    linea(61);

    for (NodoReserva *r = reservas; r != NULL; r = r->siguiente) {
        if (strcmp(r->dato.idHuesped, h->dato.id) != 0) {
            continue;
        }

        printf("\n%-7s  %-5s  %02d/%02d/%04d  %6d  %12.2f  %s",
               r->dato.idReserva, r->dato.idHabitacion,
               r->dato.fechaEntrada.dia, r->dato.fechaEntrada.mes,
               r->dato.fechaEntrada.anio, r->dato.noches, r->dato.total,
               nombreEstado(r->dato.estado));
        cantidad++;

        if (r->dato.estado == 5) {
            pagado += r->dato.total;
        }
    }
    linea(61);
    printf("\nTotal: %d reserva(s). Total pagado: RD$ %.2f\n", cantidad, pagado);
}

// Muestra un resumen del hotel al iniciar el programa
void ResumenInicial(NodoHuesped *h, NodoHabitacion *hab, NodoReserva *r) {
    int huespedes = 0, libres = 0, enCurso = 0;

    for (; h != NULL; h = h->siguiente) {
        huespedes += h->dato.activo;
    }

    for (; hab != NULL; hab = hab->siguiente) {
        libres += hab->dato.activo && hab->dato.disponible;
    }

    for (; r != NULL; r = r->siguiente) {
        enCurso += r->dato.estado >= 1 && r->dato.estado <= 4;
    }

    printf("\n=== BIENVENIDO A LITTLE BOOKING ===");
    printf("\n%-25s %d","Huespedes activos: ", huespedes);
    printf("\n%-25s %d","Habitaciones libres: ", libres);
    printf("\n%-25s %d\n","Reservas en curso: ", enCurso);
}
