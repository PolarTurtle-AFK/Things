#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reservas.h"
#include "listas.h"
#include "validaciones.h"

#define RESERVA 'R'
#define HUESPED 'G'
#define HABITACION 'H'

// Indica si el mes pertenece a la temporada alta
int esTemporadaAlta(int mes) {
    return mes == 12 || mes == 1 || mes == 7 || mes == 8;
}

// Calcula el hospedaje con descuento y recargo
float calcularHospedaje(Reserva *r) {
    float subtotal = 0.0f;

    for (int i = 1; i <= r->noches; i++) {
        subtotal += i <= 3 ? r->tarifaNoche : r->tarifaNoche * 0.85f;
    }

    if (esTemporadaAlta(r->fechaEntrada.mes)) {
        subtotal *= 1.20f;
    }

    return subtotal;
}

// Calcula servicio, ITBIS y total
void recalcularTotales(Reserva *r) {
    float base = r->subtotalHospedaje + r->subtotalConsumos;

    r->servicio = base * 0.10f;
    r->itbis = base * 0.18f;
    r->total = base + r->servicio + r->itbis;
}

// Busca una reserva a partir del ID que digite el usuario
NodoReserva *solicitarReserva(NodoReserva *inicio) {
    ListarReservas(inicio);

    while (1) {
        char *id = pedirID("ID de la reserva", RESERVA);

        if (id == NULL) {
            return NULL;
        }

        NodoReserva *reserva = buscarReserva(inicio, id);
        free(id);

        if (reserva != NULL) {
            return reserva;
        }

        printf("\nReserva no encontrada.\n");
    }
}

// Deja disponible la habitacion de una reserva
void liberarHabitacionDe(NodoReserva *reserva, NodoHabitacion *habitaciones) {
    NodoHabitacion *h = buscarHabitacion(habitaciones, reserva->dato.idHabitacion);

    if (h != NULL && h->dato.activo) {
        h->dato.disponible = 1;
    }
}

void CrearReserva(
    NodoReserva **reservas,
    NodoHuesped *huespedes,
    NodoHabitacion *habitaciones
) {

    if (reservas == NULL) {
        printf("\nNo se puede procesar la reserva.");
        return;
    }

    Reserva reserva = {0};

    NodoHuesped *huesped = NULL;
    NodoHabitacion *habitacion = NULL;
    NodoHuesped *buscarG = huespedes;
    NodoHabitacion *buscarH = habitaciones;

    char *entrada;
    char *idCompleto = NULL;
    int valido;
    int noches;
    int hayHuesped = 0;
    int hayHabitacion = 0;

    // 1. Comprobar que exista al menos un huesped activo.

    while (buscarG != NULL) {

        if (buscarG->dato.activo) {
            hayHuesped = 1;
            break;
        }

        buscarG = buscarG->siguiente;
    }

    if (!hayHuesped) {
        printf("\nNo existen huespedes activos.");
        return;
    }

    // 2. Comprobar que exista al menos una habitacion disponible.

    while (buscarH != NULL) {

        if (buscarH->dato.activo &&
            buscarH->dato.disponible) {

            hayHabitacion = 1;
            break;
        }

        buscarH = buscarH->siguiente;
    }

    if (!hayHabitacion) {
        printf("\nNo existen habitaciones disponibles.");
        return;
    }

    printf("\n========== CREAR RESERVA ==========\n");
    printf("(X) PARA SALIR\n");

    // ID autogenerado.
    if (!nuevoIdReserva(*reservas, reserva.idReserva)) {
        printf("\nNo quedan IDs disponibles.\n");
        return;
    }

    printf("\nID asignado a la reserva: %s\n", reserva.idReserva);

    // 4. Capturar ID del huesped.

    ListarHuespedes(huespedes);

    while (1) {

        printf("\nIngrese los 4 numeros del ID del huesped (X para salir): ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {

            free(entrada);
            return;
        }

        if (!generarID(&idCompleto, entrada, HUESPED)) {

            free(entrada);
            printf("\nID invalido.\n");
            continue;
        }

        huesped = buscarHuesped(huespedes, idCompleto);

        free(idCompleto);
        idCompleto = NULL;

        free(entrada);

        if (huesped == NULL) {
            printf("\nEl huesped no existe.\n");
            continue;
        }

        if (!huesped->dato.activo) {
            printf("\nEl huesped esta inactivo.\n");
            continue;
        }

        if (tieneReservas(*reservas, huesped->dato.id, 0, 1)) {
            printf("\nEl huesped ya tiene una reserva en curso.\n");
            continue;
        }

        strcpy(reserva.idHuesped, huesped->dato.id);
        break;
    }

    // 5. Capturar ID de la habitacion.

    ListarHabitaciones(habitaciones);

    while (1) {

        printf("\nIngrese los 4 numeros del ID de la habitacion (X para salir): ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {

            free(entrada);
            return;
        }

        if (!generarID(&idCompleto, entrada, HABITACION)) {

            free(entrada);
            printf("\nID invalido.\n");
            continue;
        }

        habitacion = buscarHabitacion(habitaciones, idCompleto);

        free(idCompleto);
        idCompleto = NULL;

        free(entrada);

        if (habitacion == NULL) {
            printf("\nLa habitacion no existe.\n");
            continue;
        }

        if (!habitacion->dato.activo) {
            printf("\nLa habitacion esta inactiva.\n");
            continue;
        }

        if (!habitacion->dato.disponible) {
            printf("\nLa habitacion no esta disponible.\n");
            continue;
        }

        if (habitacion->dato.tarifaNoche <= 0) {
            printf("\nLa tarifa de la habitacion no es valida.\n");
            return;
        }

        strcpy(reserva.idHabitacion, habitacion->dato.id);
        break;
    }

    // 6. Capturar fecha de entrada.

    while (1) {

        printf("\nFecha de entrada (DD/MM/AAAA): ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {

            free(entrada);
            return;
        }

        valido = validarFechaEntrada(entrada, &reserva.fechaEntrada);
        free(entrada);

        if (valido == 1) {
            break;
        }

        printf(valido == 0 ? "\nFecha invalida.\n"
                           : "\nLa fecha no puede ser anterior a hoy.\n");
    }

    // 7. Capturar cantidad de noches.

    while (1) {

        printf("\nCantidad de noches (1-30, X para cancelar): ");
        entrada = mi_gets();

        if (entrada == NULL) {
            return;
        }

        if (strcmp(entrada, "X") == 0 ||
            strcmp(entrada, "x") == 0) {

            free(entrada);
            return;
        }

        char *p = entrada;
        valido = (*p != '\0');
        noches = 0;

        while (*p != '\0') {

            if (!es_digito(*p)) {
                valido = 0;
                break;
            }

            noches = noches * 10 + (*p - '0');

            if (noches > 30) {
                valido = 0;
                break;
            }

            p++;
        }

        free(entrada);

        if (!valido || noches < 1 || noches > 30) {
            printf("\nDebe indicar entre 1 y 30 noches.\n");
            continue;
        }

        break;
    }

    reserva.noches = noches;

    // 8. Copiar tarifa de la habitacion.

    reserva.tarifaNoche = habitacion->dato.tarifaNoche;

    // 9 a 12. Calcular hospedaje y totales.
    reserva.subtotalHospedaje = calcularHospedaje(&reserva);
    recalcularTotales(&reserva);

    printf("\nTarifa por noche: %.2f", reserva.tarifaNoche);
    printf("\nSubtotal de hospedaje: %.2f", reserva.subtotalHospedaje);

    if (esTemporadaAlta(reserva.fechaEntrada.mes)) {
        printf("\n(Incluye 20%% de recargo por alta temporada)");
    }

    if (!confirmar("Desea confirmar la reserva?")) {
        printf("\nReserva cancelada.\n");
        return;
    }

    // 13. Estado inicial de la reserva.

    reserva.estado = 1;

    // 14. Insertar reserva en la lista.

    if (!insertarReserva(reservas, reserva)) {

        printf("\nNo se pudo insertar la reserva.");
        return;
    }

    // 15. Actualizar disponibilidad de la habitacion.

    habitacion->dato.disponible = 0;

    // 16. Mostrar resumen.

    printf("\n========================================");
    printf("\n       RESERVA CREADA CORRECTAMENTE");
    printf("\n========================================");

    printf("\n%-25s %s", "ID Reserva:", reserva.idReserva);
    printf("\n%-25s %s", "ID Huesped:", reserva.idHuesped);
    printf("\n%-25s %s", "ID Habitacion:", reserva.idHabitacion);

    printf("\n%-25s %02d/%02d/%04d", "Fecha entrada:",
           reserva.fechaEntrada.dia,
           reserva.fechaEntrada.mes,
           reserva.fechaEntrada.anio);

    printf("\n%-25s %d", "Noches:", reserva.noches);
    printf("\n%-25s RD$ %.2f", "Tarifa por noche:", reserva.tarifaNoche);
    printf("\n%-25s RD$ %.2f", "Subtotal hospedaje:", reserva.subtotalHospedaje);
    printf("\n%-25s RD$ %.2f", "Servicio:", reserva.servicio);
    printf("\n%-25s RD$ %.2f", "ITBIS:", reserva.itbis);
    printf("\n%-25s RD$ %.2f", "TOTAL:", reserva.total);
    printf("\n%-25s %s", "Estado:", "Reservada");

    printf("\n========================================\n");

}

// Imprime la factura de una reserva al hacer Check-out
void imprimirFactura(Reserva *r, NodoHuesped *huespedes) {
    NodoHuesped *h = buscarHuesped(huespedes, (char *)r->idHuesped);

    printf("\n\n==============================================");
    printf("\n         LITTLE BOOKING - FACTURA");
    printf("\n==============================================");
    printf("\nReserva: %s    Habitacion: %s", r->idReserva, r->idHabitacion);
    printf("\nHuesped: %s", h != NULL ? h->dato.nombre : r->idHuesped);
    printf("\nEntrada: %02d/%02d/%04d    Noches: %d", r->fechaEntrada.dia,
           r->fechaEntrada.mes, r->fechaEntrada.anio, r->noches);
    printf("\n----------------------------------------------");
    printf("\n%-28s %14.2f", "Hospedaje", r->subtotalHospedaje);

    for (int i = 0; i < r->cantConsumos; i++) {
        Consumo *c = r->consumos + i;
        printf("\n%-22.22s x%-5d %14.2f", c->descripcion, c->cantidad, c->subtotal);
    }

    printf("\n----------------------------------------------");
    printf("\n%-28s %14.2f", "Servicio (10%)", r->servicio);
    printf("\n%-28s %14.2f", "ITBIS (18%)", r->itbis);
    printf("\n%-28s %14.2f", "TOTAL A PAGAR RD$", r->total);
    printf("\n==============================================");
    printf("\n        Gracias por su preferencia");
}

void CambiarEstadoReserva(NodoReserva *reservas, NodoHuesped *huespedes,
                          NodoHabitacion *habitaciones) {
    if (reservas == NULL) {
        printf("\nNo hay reservas registradas.\n");
        return;
    }

    printf("\n --- CAMBIAR ESTADO DE RESERVA ---");
    NodoReserva *reserva = solicitarReserva(reservas);

    if (reserva == NULL) {
        return;
    }

    if (reserva->dato.estado == 0 || reserva->dato.estado == 5) {
        printf("\nLa reserva ya esta cerrada.\n");
        return;
    }

    printf("\nEstado actual: %s", nombreEstado(reserva->dato.estado));
    printf("\n1. Reservada  2. Check-in  3. En estadia  4. Check-out  5. Pagada\n");

    int nuevo = leer_opcion(1, 5);

    if (nuevo == -1) {
        return;
    }

    if (nuevo != reserva->dato.estado + 1) {
        printf("\nSolo puede avanzar al estado siguiente (%s).\n",
               nombreEstado(reserva->dato.estado + 1));
        return;
    }

    if (!confirmar("Desea confirmar el cambio de estado?")) {
        return;
    }

    reserva->dato.estado = nuevo;
    printf("\nEstado actualizado: %s", nombreEstado(nuevo));

    if (nuevo == 4) {
        recalcularTotales(&reserva->dato);
        imprimirFactura(&reserva->dato, huespedes);
    } else if (nuevo == 5) {
        liberarHabitacionDe(reserva, habitaciones);
        printf("\nHabitacion liberada.");
    }

    printf("\n");
}

void AnularReserva(NodoReserva *reservas, NodoHabitacion *habitaciones) {
    if (reservas == NULL) {
        printf("\nNo hay reservas registradas.\n");
        return;
    }

    printf("\n --- ANULAR RESERVA ---");
    NodoReserva *reserva = solicitarReserva(reservas);

    if (reserva == NULL) {
        return;
    }

    if (reserva->dato.estado != 1 && reserva->dato.estado != 2) {
        printf("\nSolo se pueden anular reservas en estado Reservada o Check-in.\n");
        return;
    }

    if (confirmar("Desea anular la reserva?")) {
        reserva->dato.estado = 0;
        liberarHabitacionDe(reserva, habitaciones);
        printf("\nReserva anulada.\n");
    }
}

void VerDetalleReserva(NodoReserva *reservas, NodoHuesped *huespedes,
                       NodoHabitacion *habitaciones) {
    if (reservas == NULL) {
        printf("\nNo hay reservas registradas.\n");
        return;
    }

    printf("\n--- DETALLE DE RESERVA ---");

    NodoReserva *reserva = solicitarReserva(reservas);

    if (reserva == NULL) {
        return;
    }

    Reserva *r = &reserva->dato;
    NodoHuesped *huesped = buscarHuesped(huespedes, r->idHuesped);
    NodoHabitacion *habitacion = buscarHabitacion(habitaciones, r->idHabitacion);

    if (huesped == NULL || habitacion == NULL) {
        printf("\nError: no se encontraron los datos asociados.\n");
        return;
    }

    printf("\nID reserva: %s", r->idReserva);
    printf("\nHuesped: %s (%s)", huesped->dato.nombre, huesped->dato.id);
    printf("\nHabitacion: %s (%s)", habitacion->dato.id, habitacion->dato.tipo);
    printf("\nFecha de entrada: %02d/%02d/%04d", r->fechaEntrada.dia,
           r->fechaEntrada.mes, r->fechaEntrada.anio);
    printf("\nNoches: %d  Tarifa por noche: %.2f", r->noches, r->tarifaNoche);
    printf("\nConsumos (%d):", r->cantConsumos);

    for (int i = 0; i < r->cantConsumos; i++) {
        Consumo *c = r->consumos + i;
        printf("\n  %d. %s x%d a %.2f = %.2f", i + 1, c->descripcion,
               c->cantidad, c->precioUnitario, c->subtotal);
    }

    printf("\nSubtotal hospedaje: %.2f", r->subtotalHospedaje);
    printf("\nSubtotal consumos: %.2f", r->subtotalConsumos);
    printf("\nServicio (10%%): %.2f", r->servicio);
    printf("\nITBIS (18%%): %.2f", r->itbis);
    printf("\nTotal: %.2f", r->total);
    printf("\nEstado: %s\n", nombreEstado(r->estado));
}

// Pide un dato del consumo; devuelve NULL si se cancela
char *pedirDato(char *mensaje) {
    printf("\n%s (X para cancelar): ", mensaje);
    char *entrada = mi_gets();

    if (entrada != NULL && esCancelar(entrada)) {
        free(entrada);
        return NULL;
    }

    return entrada;
}

void RegistrarConsumo(NodoReserva *reservas) {
    if (reservas == NULL) {
        printf("\nNo hay reservas registradas.\n");
        return;
    }

    printf("\n--- REGISTRAR CONSUMO ---");

    NodoReserva *reserva = solicitarReserva(reservas);

    if (reserva == NULL) {
        return;
    }

    if (reserva->dato.estado != 3) {
        printf("\nLa reserva no se encuentra en estadia.\n");
        return;
    }

    if (reserva->dato.cantConsumos >= 10) {
        printf("\nLa reserva alcanzo el limite de consumos.\n");
        return;
    }

    Consumo nuevo = {0};
    char *entrada;

    while (1) {
        if ((entrada = pedirDato("Descripcion del consumo")) == NULL) {
            return;
        }

        if (validarDescripcion(entrada) &&
            strlen(entrada) < sizeof(nuevo.descripcion)) {
            strcpy(nuevo.descripcion, entrada);
            free(entrada);
            break;
        }

        printf("Descripcion invalida.\n");
        free(entrada);
    }

    while (nuevo.cantidad == 0) {
        if ((entrada = pedirDato("Cantidad (1 a 1000)")) == NULL) {
            return;
        }

        nuevo.cantidad = convertirEntero(entrada, 1000);
        free(entrada);

        if (nuevo.cantidad == 0) {
            printf("Cantidad invalida.\n");
        }
    }

    while (1) {
        if ((entrada = pedirDato("Precio unitario")) == NULL) {
            return;
        }

        int valido = convertirMonto(entrada, &nuevo.precioUnitario);
        free(entrada);

        if (valido) {
            break;
        }

        printf("Precio invalido.\n");
    }

    nuevo.subtotal = nuevo.cantidad * nuevo.precioUnitario;

    reserva->dato.consumos[reserva->dato.cantConsumos] = nuevo;
    reserva->dato.cantConsumos++;
    reserva->dato.subtotalConsumos += nuevo.subtotal;
    recalcularTotales(&reserva->dato);

    printf("\nConsumo registrado. Subtotal de consumos: %.2f\n",
           reserva->dato.subtotalConsumos);
}
