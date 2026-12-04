#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include "listas.h"

int leer_opcion(int min, int max);

char *mi_gets(void);

int es_letra(char c);
int es_digito(char c);

void elimina_esp_demas(char *s);

int validarTexto(char *texto);
int validarNombre(char *texto);
int validarDescripcion(char *texto);
int validarTelefono(char **telefono);

int validarID(char *id);
int generarID(char **destino, char *numero, char prefijo);

int validarFecha(char *fecha, Fecha *resultado);

int validarFechaEntrada(char *texto, Fecha *resultado);
int esCancelar(char *texto);
char *pedirID(char *mensaje, char prefijo);
int confirmar(char *mensaje);
int convertirEntero(char *texto, int max);
int convertirMonto(char *texto, float *monto);
void pausar(void);
#endif