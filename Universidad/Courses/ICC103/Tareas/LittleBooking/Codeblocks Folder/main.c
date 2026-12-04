#include <stdio.h>
#include "menus.h"
#include "listas.h"
#include "archivos.h"
#include "validaciones.h"
#include "reportes.h"

// Carga los datos, muestra el menu principal, guarda y libera
int main() {
    NodoHuesped *huespedes = NULL;
    NodoHabitacion *habitaciones = NULL;
    NodoReserva *reservas = NULL;
    int op;

    cargarDatos(&huespedes, &habitaciones, &reservas);
    ResumenInicial(huespedes, habitaciones, reservas);
    pausar();

    do {
        MenuPrincipal();
        op = leer_opcion(0, 4);

        switch (op) {
            case 1: GestionarHuespedes(&huespedes, reservas); break;
            case 2: GestionarHabitaciones(&habitaciones, reservas); break;
            case 3: GestionarReservas(&reservas, huespedes, habitaciones); break;
            case 4: GestionarReportes(huespedes, habitaciones, reservas); break;
        }
    } while (op > 0);

    if (guardarDatos(huespedes, habitaciones, reservas)) {
        printf("\nDatos guardados. Hasta luego.\n");
    } else {
        printf("\nError al guardar los datos.\n");
    }

    liberarHuespedes(&huespedes);
    liberarHabitaciones(&habitaciones);
    liberarReservas(&reservas);
    pausar();

    return 0;
}
