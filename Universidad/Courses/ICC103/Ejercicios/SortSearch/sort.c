

void burbuja(int *lista, int tamano)
{ // recibe la lista y su tamaño
    for (int i = 0; i < tamano - 1; i++)
    { // una vuelta por número
        for (int j = 0; j < tamano - 1 - i; j++)
        {                                // recorre los pares
            int *actual = lista + j;     // dirección del actual
            int *siguiente = actual + 1; // dirección del de al lado
            if (*actual > *siguiente)
            {                         // ¿están al revés?
                int temp = *actual;   // guarda el actual
                *actual = *siguiente; // el menor va a la izquierda
                *siguiente = temp;    // el mayor va a la derecha
            }
        }
    }
}

void burbuja(int *lista, int tamano)
{
    // Bucle exterior de pasadas
    for (int i = 0; i < tamano - 1; i++){       
        // Bucle interior comparando pares
        for (int j = 0; j < tamano - i - 1; j++){   
            // Puntero a la casilla actual
            int *actual = lista + j;          
            // Puntero a la casilla de al lado      
            int *siguiente = actual + 1;         
            // Si el de la izquierda es mayor, están al revés   
            if (*actual > *siguiente){            
                // Se asigna variable temporal para no perder el valor  
                int temp = *actual;          
                // Se pasa el menor a la posición actual       
                *actual = *siguiente;   
                // Se coloca el valor temporal en la siguiente posición            
                *siguiente = temp;                  
            }
        }
    }
}
void insercion(int *a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int x = *(a + i), j = i - 1;
        while (j >= 0 && *(a + j) > x)
        {
            *(a + j + 1) = *(a + j);
            j--;
        }
        *(a + j + 1) = x;
    }
}
void insercion(int *a, int n)
{
    // Empieza desde el segundo elemento
    for (int i = 1; i < n; i++){            
        // x guarda el número a colocar y j apunta a la izquierda
        int x = *(a + i), j = i - 1; 
        // Revisa hacia atrás mientras sean mayores
        while (j >= 0 && *(a + j) > x){     
            // Corre el número a la derecha para hacer espacio                       
            *(a + j + 1) = *(a + j); 
            // Retrocede una posición
            j--;                     
        }
        // Inserta el número guardado en el hueco libre
        *(a + j + 1) = x; 
    }
}

void seleccion(int *a, int n)
{
    for (int fin = n - 1; fin > 0; fin--)
    {
        int max = 0;
        for (int j = 1; j <= fin; j++)
            if (*(a + j) > *(a + max))
                max = j;
        int t = *(a + max);
        *(a + max) = *(a + fin);
        *(a + fin) = t;
    }
}

void seleccion(int *a, int n)
{
    // Reduce el rango de la lista a ordenar
    for (int fin = n - 1; fin > 0; fin--){        
        // Asume que el primer elemento es el mayor        
        int max = 0; 
        for (int j = 1; j <= fin; j++)
            // Si halla uno mayor, actualiza el índice
            if (*(a + j) > *(a + max))
                max = j;        
        // Guarda el mayor en temporal 
        int t = *(a + max);      
        // Mueve el último elemento a la posición del mayor
        *(a + max) = *(a + fin); 
        // Coloca el mayor en su posición final al fondo
        *(a + fin) = t;          
    }
}

void shell(int *a, int n)
{
    for (int gap = n / 2; gap > 0; gap /= 2)
        for (int i = gap; i < n; i++)
        {
            int x = *(a + i), j = i;
            while (j >= gap && *(a + j - gap) > x)
            {
                *(a + j) = *(a + j - gap);
                j -= gap;
            }
            *(a + j) = x;
        }
}

void shell(int *a, int n)
{
    // Comienza con la mitad de la distancia y la va reduciendo a la mitad en cada vuelta
    for (int gap = n / 2; gap > 0; gap /= 2)
        // Recorre la lista desde el espacio actual hasta el final
        for (int i = gap; i < n; i++){
            // x guarda el número a colocar y j cuenta las casillas anteriores
            int x = *(a + i), j = i;
            // Revisa hacia atrás comparando con el elemento que está lejos según el espacio
            while (j >= gap && *(a + j - gap) > x){
                // Si el lejano es mayor, se copia a esta casilla
                *(a + j) = *(a + j - gap);
                // j retrocede un paso de tamaño gap
                j -= gap;
            }
            // Al terminar, el número se escribe en el hueco que quedó libre
            *(a + j) = x;
        }
}

void quick(int *a, int ini, int fin)
{
    if (ini >= fin)
        return;
    int p = *(a + fin), i = ini;
    for (int j = ini; j < fin; j++)
        if (*(a + j) < p)
        {
            int t = *(a + i);
            *(a + i) = *(a + j);
            *(a + j) = t;
            i++;
        }
    *(a + fin) = *(a + i);
    *(a + i) = p;
    quick(a, ini, i - 1);
    quick(a, i + 1, fin);   
}

void quick(int *a, int ini, int fin)
{
    // Caso base: si inicio no está antes de fin, hay 0 o 1 número y termina
    if (ini >= fin)
        return;
    // p es el pivote (último número) y i marca la zona de menores
    int p = *(a + fin), i = ini;
    // Recorre buscando elementos menores al pivote
    for (int j = ini; j < fin; j++)
        if (*(a + j) < p){
            // Variable temporal para realizar el intercambio
            int t = *(a + i);
            *(a + i) = *(a + j);
            *(a + j) = t;
            // Avanza la zona de menores
            i++;
        }
    // Coloca el pivote en su posición final correcta
    *(a + fin) = *(a + i);
    *(a + i) = p;
    // Llamada recursiva para la mitad izquierda
    quick(a, ini, i - 1);
    // Llamada recursiva para la mitad derecha
    quick(a, i + 1, fin);
}

void mezcla(int *a, int *t, int ini, int fin)
{
    if (ini >= fin)
        return;
    int m = (ini + fin) / 2;
    mezcla(a, t, ini, m);
    mezcla(a, t, m + 1, fin);
    int i = ini, j = m + 1, k = ini;
    while (i <= m && j <= fin)
        *(t + k++) = (*(a + i) <= *(a + j)) ? *(a + i++) : *(a + j++);
    while (i <= m)
        *(t + k++) = *(a + i++);
    while (j <= fin)
        *(t + k++) = *(a + j++);
    for (k = ini; k <= fin; k++)
        *(a + k) = *(t + k);
}

void mezcla(int *a, int *t, int ini, int fin)
{
    // Caso base: si el subgrupo tiene un solo elemento o ninguno
    if (ini >= fin)
        return;
    // Calcula la mitad del rango
    int m = (ini + fin) / 2;
    // Ordena la mitad izquierda recursivamente
    mezcla(a, t, ini, m);
    // Ordena la mitad derecha recursivamente
    mezcla(a, t, m + 1, fin);
    
    // Punteros para recorrer ambas mitades y la lista temporal
    int i = ini, j = m + 1, k = ini;
    // Compara ambas mitades y copia el menor a la lista temporal
    while (i <= m && j <= fin)
        *(t + k++) = (*(a + i) <= *(a + j)) ? *(a + i++) : *(a + j++);
    // Copia los elementos sobrantes de la mitad izquierda si quedan
    while (i <= m)
        *(t + k++) = *(a + i++);
    // Copia los elementos sobrantes de la mitad derecha si quedan
    while (j <= fin)
        *(t + k++) = *(a + j++);
    // Pasa los elementos ya ordenados de la lista temporal de regreso a la lista original
    for (k = ini; k <= fin; k++)
        *(a + k) = *(t + k);
}