
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "validaciones.h"
#include "listas.h"

int leer_opcion(int min, int max) {
    if (min > max) {
        return -1;
    }

    while (1) {
        printf("Seleccione una opcion: ");

        char *linea = mi_gets();

        if (linea == NULL) {
            printf("\nFin de entrada o error de lectura.\n");
            return -1;
        }

        // Comprueba que sea exactamente un digito
        if (*linea != '\0' &&
            *(linea+1) == '\0' &&
            es_digito(*linea)) {

            int opcion = *linea - '0';

            free(linea);

            if (opcion >= min && opcion <= max) {
                return opcion;
            }

        } else {
            free(linea);
        }

        printf("Opcion invalida. Intente nuevamente.\n");
    }
}


// Lee una linea completa utilizando memoria dinamica
char *mi_gets(void) {
    int c;
    int i = 0;
    int capacidad = 16;

    char *s = malloc(capacidad * sizeof(char));

    if (s == NULL) {
        return NULL;
    }

    while ((c = getchar()) != '\n' && c != EOF) {

        // Si no hay espacio suficiente, aumenta la capacidad
        if (i + 1 >= capacidad) {
            capacidad *= 2;

            char *temp = realloc(s, capacidad * sizeof(char));

            if (temp == NULL) {
                free(s);
                return NULL;
            }

            s = temp;
        }

        *(s + i) = (char)c;
        i++;
    }

    // Si llego a EOF sin leer ningun caracter, no hay entrada
    if (c == EOF && i == 0) {
        free(s);
        return NULL;
    }

    *(s + i) = '\0';

    return s;
}

// Comprueba si es una letra del alfabeto ingles
int es_letra(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z');
}

// Comprueba si es un digito entre 0 y 9
int es_digito(char c) {
    return c >= '0' && c <= '9';
}

// Elimina espacios iniciales y finales y reduce espacios consecutivos
void elimina_esp_demas(char *s) {
    if (s == NULL) {
        return;
    }

    char *r = s;
    char *w = s;

    int espacio = 0;

    // Ignora los espacios iniciales
    while (*r == ' ') {
        r++;
    }

    // Recorre y normaliza el texto
    while (*r != '\0') {

        if (*r == ' ') {
            if (!espacio) {
                *w = ' ';
                w++;
                espacio = 1;
            }
        } else {
            *w = *r;
            w++;
            espacio = 0;
        }

        r++;
    }

    // Elimina el ultimo espacio si existe
    if (w > s && *(w - 1) == ' ') {
        w--;
    }

    *w = '\0';
}

// Limpia el texto y comprueba que no este vacio
int validarTexto(char *texto) {
    if (texto == NULL) {
        return 0;
    }

    elimina_esp_demas(texto);

    return *texto != '\0';
}

// Valida nombres: letras, espacios y guiones
int validarNombre(char *texto) {
    if (!validarTexto(texto)) {
        return 0;
    }

    char *p = texto;
    char *fin = texto + strlen(texto);

    // Debe comenzar y terminar con una letra
    if (!es_letra(*p) || !es_letra(*(fin - 1))) {
        return 0;
    }

    // Comprueba todos los caracteres
    while (p < fin) {
        if (!es_letra(*p) && *p != ' ' && *p != '-') {
            return 0;
        }

        p++;
    }

    return 1;
}

// Valida descripciones: letras, digitos, espacios y guiones
int validarDescripcion(char *texto) {
    if (!validarTexto(texto)) {
        return 0;
    }

    char *p = texto;

    while (*p != '\0') {
        if (!es_letra(*p) &&
            !es_digito(*p) &&
            *p != ' ' &&
            *p != '-') {

            return 0;
        }

        p++;
    }

    return 1;
}

// Valida telefonos con formato ###-###-#### y auto-formatea si se ingresan 10 digitos seguidos.
// Recibe un doble puntero a la cadena dinamica. Retorna 1 si es valido, 0 si no.
int validarTelefono(char **telefono) {
    if (telefono == NULL || !validarTexto(*telefono)) {
        return 0;
    }

    char *t = *telefono;
    int len = (int)strlen(t);

    // Caso 1: Ya viene con el formato ###-###-#### (12 caracteres)
    if (len == 12) {
        for (int i = 0; i < 12; i++) {
            char c = *(t + i);
            if (i == 3 || i == 7) {
                if (c != '-') return 0;
            } else if (!es_digito(c)) {
                return 0;
            }
        }
        return 1;
    }

    // Caso 2: Vienen exactamente 10 digitos seguidos (ej. 8095551234)
    if (len == 10) {
        for (int i = 0; i < 10; i++) {
            if (!es_digito(*(t + i))) {
                return 0;
            }
        }

        char *formateado = malloc(13 * sizeof(char));
        if (formateado == NULL) {
            return 0;
        }

        sprintf(formateado, "%.3s-%.3s-%.4s", t, t + 3, t + 6);
        free(*telefono);
        *telefono = formateado;
        return 1;
    }

    return 0;
}

int validarID(char *numero) {
    if (numero == NULL) {
        return 0;
    }

    int contador = 0;

    for (char *p = numero; *p != '\0'; p++) {
        if (!es_digito(*p)) {
            return 0;
        }

        contador++;
    }

    return contador==4;
}

int generarID(char **destino, char *numero, char prefijo) {

    if (destino == NULL || numero == NULL) {
        return 0;
    }

    *destino = NULL;

    if (!validarID(numero)) {
        return 0;
    }

    if (prefijo != 'H' && prefijo != 'G' && prefijo != 'R') {
        return 0;
    }

    *destino = malloc(6 * sizeof(char));

    if (*destino == NULL) {
        return 0;
    }

    **destino = prefijo;
    strcpy(*destino + 1, numero);

    return 1;
}


int validarFecha(char *fecha, Fecha *resultado) {

    if (fecha == NULL || resultado == NULL) {
        return 0;
    }

    // El formato DD/MM/AAAA tiene exactamente 10 caracteres.
    if (strlen(fecha) != 10) {
        return 0;
    }

    char *p = fecha;

    // Comprobar las barras.
    if (*(p + 2) != '/' || *(p + 5) != '/') {
        return 0;
    }

    // Comprobar que los demas caracteres sean digitos.
    for (int i = 0; i < 10; i++) {

        if (i == 2 || i == 5) {
            continue;
        }

        if (!es_digito(*(p + i))) {
            return 0;
        }
    }

    // Convertir los caracteres a numeros.
    int dia = (*(p) - '0') * 10 + (*(p + 1) - '0');

    int mes = (*(p + 3) - '0') * 10 + (*(p + 4) - '0');

    int anio = (*(p + 6) - '0') * 1000 +
               (*(p + 7) - '0') * 100 +
               (*(p + 8) - '0') * 10 +
               (*(p + 9) - '0');

    // Comprobar rangos generales.
    if (anio < 1900 || mes < 1 || mes > 12 || dia < 1) {
        return 0;
    }

    // Determinar si el año es bisiesto.
    int bisiesto = (anio % 400 == 0) ||
                   (anio % 4 == 0 && anio % 100 != 0);

    // Dias permitidos por mes.
    int diasMes;

    if (mes == 2) {
        diasMes = bisiesto ? 29 : 28;
    }
    else if (mes == 4 || mes == 6 ||
             mes == 9 || mes == 11) {
        diasMes = 30;
    }
    else {
        diasMes = 31;
    }

    if (dia > diasMes) {
        return 0;
    }

    // Guardar la fecha validada.
    resultado->dia = dia;
    resultado->mes = mes;
    resultado->anio = anio;

    return 1;
}

// Indica si el usuario escribio X para cancelar
int esCancelar(char *texto) {
    return strcmp(texto, "X") == 0 || strcmp(texto, "x") == 0;
}

// Pide los 4 numeros de un ID y devuelve el ID completo
char *pedirID(char *mensaje, char prefijo) {
    while (1) {
        printf("\n%s (4 numeros, X para cancelar): ", mensaje);
        char *entrada = mi_gets();
        char *id = NULL;

        if (entrada == NULL) {
            return NULL;
        }

        if (esCancelar(entrada)) {
            free(entrada);
            return NULL;
        }

        if (generarID(&id, entrada, prefijo)) {
            free(entrada);
            return id;
        }

        printf("ID invalido. Debe contener exactamente 4 numeros.\n");
        free(entrada);
    }
}

// Pide una respuesta S o N
int confirmar(char *mensaje) {
    while (1) {
        printf("\n%s (S/N): ", mensaje);
        char *r = mi_gets();

        if (r == NULL) {
            return 0;
        }

        int si = strcmp(r, "S") == 0 || strcmp(r, "s") == 0;
        int no = strcmp(r, "N") == 0 || strcmp(r, "n") == 0;
        free(r);

        if (si || no) {
            return si;
        }

        printf("Respuesta invalida. Escriba S o N.\n");
    }
}

// Convierte un texto en entero entre 1 y max
int convertirEntero(char *texto, int max) {
    int n = 0;

    for (char *p = texto; *p != '\0'; p++) {
        if (!es_digito(*p)) {
            return 0;
        }

        n = n * 10 + (*p - '0');

        if (n > max) {
            return 0;
        }
    }

    return n;
}

// Convierte un texto en un monto mayor que 0 y menor que 1 millon
int convertirMonto(char *texto, float *monto) {
    int digitos = 0, puntos = 0;

    for (char *p = texto; *p != '\0'; p++) {
        if (es_digito(*p)) {
            digitos++;
        } else if (*p == '.' && puntos == 0) {
            puntos++;
        } else {
            return 0;
        }
    }

    if (digitos == 0) {
        return 0;
    }

    float valor = (float)atof(texto);

    if (valor <= 0 || valor >= 1000000) {
        return 0;
    }

    *monto = valor;
    return 1;
}

// Detiene la pantalla hasta que el usuario continue
void pausar(void) {
    printf("\n");
    system("PAUSE");
}

// Valida la fecha de entrada: 1 correcta, 0 invalida, -1 anterior a hoy
int validarFechaEntrada(char *texto, Fecha *resultado) {
    if (!validarFecha(texto, resultado)) {
        return 0;
    }

    time_t ahora = time(NULL);
    struct tm *hoy = localtime(&ahora);

    if (hoy == NULL) {
        return 0;
    }

    long fecha = resultado->anio * 10000L + resultado->mes * 100 + resultado->dia;
    long actual = (hoy->tm_year + 1900) * 10000L + (hoy->tm_mon + 1) * 100 + hoy->tm_mday;

    return fecha < actual ? -1 : 1;
}
