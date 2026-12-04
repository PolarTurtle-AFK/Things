#include <stdio.h>
#include <math.h>

int saltos(int *a, int n, int x)
{
    int salto = (int)sqrt(n), ant = 0;
    int fin = salto < n ? salto : n;

    printf("\n--- INICIO DE LA BUSQUEDA ---\n");

    // Fase de saltos de bloque en bloque
    while (ant < n && *(a + fin - 1) < x)
    {
        printf("Saltamos al indice %d, el numero que esta es %d (menor que %d). Saltamos!\n", 
               fin - 1, *(a + fin - 1), x);
        ant = fin;
        fin += salto;
        if (fin > n)
            fin = n;
    }

    printf("El numero en el indice %d es %d (mayor o igual a %d). Hacemos busqueda secuencial hacia atras en este bloque.\n", 
           fin - 1, *(a + fin - 1), x);

    // Fase de busqueda secuencial hacia atras dentro del bloque
    for (int i = fin - 1; i >= ant; i--)
    {
        printf("-- Revisando indice %d -> valor %d\n", i, a[i]);
        if (a[i] == x)
            return i;
    }

    return -1;
}

int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(arr) / sizeof(arr[0]);    
    int objetivo = 23;

    printf("Array base: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nBuscando el numero: %d\n", objetivo);

    int resultado = saltos(arr, n, objetivo);

    if (resultado != -1) {
        printf("\nElemento %d encontrado en el indice %d\n", objetivo, resultado);
    } else {
        printf("\nEl elemento %d no esta en el arreglo.\n", objetivo);
    }

    return 0;
}