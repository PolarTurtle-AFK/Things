#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

typedef struct 
{ 
    int dia; 
    int mes; 
    int anio; 
} Fecha; 
  
typedef struct 
{ 
    char id[6]; 
    char nombre[50]; 
    char telefono[15]; 
    int activo;          // 1 activo, 0 inactivo 
} Huesped;

typedef struct 
{ 
    char id[6]; 
    char tipo[15];       // Sencilla, Doble o Suite 
    float tarifaNoche; 
    int disponible;      // 1 disponible, 0 ocupada o en mantenimiento 
    int activo;          // 1 activa, 0 inactiva 
} Habitacion; 
  
typedef struct 
{ 
    char descripcion[40]; 
    int cantidad; 
    float precioUnitario; 
    float subtotal; 
} Consumo; 
  
typedef struct 
{ 
    char idReserva[6]; 
    char idHuesped[6]; 
    char idHabitacion[6]; 
    Fecha fechaEntrada; 
    int noches; 
    float tarifaNoche;   // tarifa de la habitacion al momento de reservar 
    int cantConsumos; 
    Consumo consumos[10]; 
    float subtotalHospedaje; 
    float subtotalConsumos; 
    float servicio; 
    float itbis; 
    float total; 
    int estado;          // 0 anulada, 1 reservada, 2 check-in, 
                         // 3 en estadia, 4 check-out, 5 pagada 
} Reserva;

#endif