#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct
{
    char id[6];
    char nombre[50];
    char telefono[15];
    int activo; // 1 activo, 0 inactivo
} HUESPED;

typedef struct nodohuesped
{
    HUESPED huesped;
   // struct nodohuesped *anterior; para que sea doblemente enlazada
    struct nodohuesped *proximo;
} NODOHUESPED;

HUESPED leer_huesped();
void crear_nodo_cabeza(NODOHUESPED **, HUESPED);
void crear_nodo_cola(NODOHUESPED **, HUESPED);
void listar_huesped(NODOHUESPED *);
void liberar_nodo_huesped(NODOHUESPED *);
void inactivar_huesped(NODOHUESPED *, char *);
void eliminar_nodo_huesped(NODOHUESPED **, char *);

int main()
{
    NODOHUESPED *cabeza, *cola;
    cabeza = cola = NULL;
    int n, i;
    FILE *fhuesped;

    printf("Digite cantidad de huesped: ");
    scanf("%d",&n);
    HUESPED h;

    fhuesped = fopen("huespedes.dat","a+b");

    for(i=0; i<n; i++)
    {
        h = leer_huesped();
        fwrite(&h,sizeof(HUESPED),1,fhuesped);
        if(i==0)//si es el primer elemento de la lista, este será mi cabeza
        {
            crear_nodo_cabeza(&cabeza, h);
            cola=cabeza; //se toma a su vez como nodo cola para los próximos
        }
        else
            crear_nodo_cola(&cola, h);


    }
    fclose(fhuesped);
    NODOHUESPED *indice;

    listar_huesped(cabeza);
    char *idbuscar;
    idbuscar = (char *)malloc(6*sizeof(char));

    printf("\nDigite ID huesped a inactivar: ");
    gets(idbuscar);

    inactivar_huesped(cabeza, idbuscar);
    listar_huesped(cabeza);

    printf("\nDigite ID huesped a eliminar: ");
    gets(idbuscar);

    eliminar_nodo_huesped(&cabeza, idbuscar);
    listar_huesped(cabeza);

    liberar_nodo_huesped(cabeza);

    system("PAUSE");
    return 0;
}
HUESPED leer_huesped()
{
    HUESPED h;

    getchar();
    printf("\nDigite ID: ");
    gets(h.id);
    printf("\nDigite nombre: ");
    gets(h.nombre);
    printf("\nDigite tel%cfono: ",130);
    gets(h.telefono);
    h.activo = 1; //por defecto un huesped se crea activo

    return h;
}

void crear_nodo_cabeza(NODOHUESPED **cabeza, HUESPED h)
{
    NODOHUESPED *pnuevo;
    pnuevo = (NODOHUESPED *)malloc(sizeof(NODOHUESPED));
    if(pnuevo==NULL)
    {
        printf("\nError creando nodo.\n");
        return;
    }
    pnuevo->huesped = h;
   // pnuevo->anterior = NULL;
    pnuevo->proximo = *cabeza;
    *cabeza = pnuevo;
}

void crear_nodo_cola(NODOHUESPED **cola, HUESPED h)
{
    NODOHUESPED *pnuevo;
    pnuevo = (NODOHUESPED *)malloc(sizeof(NODOHUESPED));
    if(pnuevo==NULL)
    {
        printf("\nError creando nodo.\n");
        return;
    }
    pnuevo->huesped = h;
    pnuevo->proximo = NULL;
    (*cola)->proximo = pnuevo;

    *cola = pnuevo;
}
void listar_huesped(NODOHUESPED *cabeza)
{
    NODOHUESPED *indice;
    for(indice=cabeza; indice; indice=indice->proximo)
    //for(indice=cabeza; indice->proximo!=NULL; indice=indice->proximo)
        printf("\n%6s%20s%12s%10s\n",indice->huesped.id
                                  ,indice->huesped.nombre
                                  ,indice->huesped.telefono
                                  ,(indice->huesped.activo) > 0 ? "Activo" : "Inactivo");
}

void liberar_nodo_huesped(NODOHUESPED *cabeza)
{
    NODOHUESPED *indice, *temp;
    for(indice=cabeza; indice; indice=temp)
    {
        temp = indice->proximo;   // guardar el siguiente antes de liberar
        free(indice);
    }

}
void inactivar_huesped(NODOHUESPED *cabeza, char *idbuscar)
{
    NODOHUESPED *indice;
    for(indice=cabeza; indice; indice=indice->proximo)
    {
        if(strcmp(indice->huesped.id,idbuscar)==0)
            indice->huesped.activo = 0;
    }
}
void eliminar_nodo_huesped(NODOHUESPED **cabeza, char *idbuscar)
{
    NODOHUESPED *indice, *anterior;
    for(indice = *cabeza; indice; anterior = indice, indice = indice->proximo)
    {
        if(strcmp(indice->huesped.id,idbuscar)==0)
        {
            if(indice == *cabeza)
                *cabeza = (*cabeza)->proximo;
            else
                anterior->proximo = indice->proximo;

            free(indice);
            return;
        }
    }
}
