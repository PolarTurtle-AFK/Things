// devuelve la posición, o -1 si no está
int secuencial(int *a, int n, int x)
{
    // Recorre la lista elemento por elemento desde el inicio
    for (int i = 0; i < n; i++)
        // Compara el valor de la casilla actual con el número buscado
        if (*(a + i) == x)
            // Si coincide, devuelve la posición exacta
            return i;
    // Si termina el bucle y no lo encuentra, devuelve -1
    return -1;
}

// la lista debe estar ordenada
int binaria(int *a, int n, int x)
{
    // Define los límites inferior y superior del rango de búsqueda
    int lo = 0, hi = n - 1;
    // Se repite mientras el rango de búsqueda sea válido
    while (lo <= hi)
    {
        // Calcula exactamente la posición del elemento que está en el medio
        int mid = (lo + hi) / 2;
        // Si el número del medio es el buscado, devuelve su posición de inmediato
        if (*(a + mid) == x)
            return mid;
        // Si el número buscado es mayor, descartamos la mitad izquierda
        if (*(a + mid) < x)
            lo = mid + 1;
        // Si es menor, descartamos la mitad derecha
        else
            hi = mid - 1;
    }
    // Si el rango se agota y no aparece, devuelve -1
    return -1;
}

int interpolacion(int *a, int n, int x)
{
    // Define los límites inferior y superior
    int lo = 0, hi = n - 1;
    // Se repite mientras el valor esté dentro del rango actual de los extremos
    while (lo <= hi && x >= *(a + lo) && x <= *(a + hi))
    {
        // Evita división por cero si ambos extremos tienen el mismo valor
        if (*(a + hi) == *(a + lo))
            return *(a + lo) == x ? lo : -1;
        // Calcula de forma estimada la posición donde probablemente se encuentra el número
        int pos =
            lo + (x - *(a + lo)) * (hi - lo) / (*(a + hi) - *(a + lo));
        // Si acierta en la posición estimada, devuelve el índice
        if (*(a + pos) == x)
            return pos;
        // Si el valor estimado es menor, descarta la parte izquierda
        if (*(a + pos) < x)
            lo = pos + 1;
        // Si es mayor, descarta la parte derecha
        else
            hi = pos - 1;
    }
    // Si no se encuentra, devuelve -1
    return -1;
}

#include <math.h>
int saltos(int *a, int n, int x)
{
    // Calcula el tamaño del salto (la raíz cuadrada del total) y el inicio del bloque
    int salto = (int)sqrt(n), ant = 0;
    // Define el final del primer bloque asegurándose de no salir de los límites
    int fin = salto < n ? salto : n;
    // Salta de bloque en bloque mientras el último elemento del bloque sea menor al buscado
    while (ant < n && *(a + fin - 1) < x)
    {
        ant = fin;
        fin += salto;
        if (fin > n)
            fin = n;
    }
    // Realiza una búsqueda secuencial tradicional dentro del bloque donde debe estar
    for (int i = ant; i < fin; i++)
        if (*(a + i) == x)
            return i;
    // Si no aparece tras revisar el bloque, devuelve -1
    return -1;
}