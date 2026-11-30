#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct
{
    char codigo[12];
    char descripcion[50];
    int condicion;
    float monto;
} INFOMULTA;

typedef struct nodomulta
{
    INFOMULTA multa;
    struct nodomulta *proximo;
    struct nodomulta *anterior;
} NODOMULTA;

void crear_nodocabeza(INFOMULTA, NODOMULTA **);
void ImprimirListadoMulta(NODOMULTA *);
void salvar_multa(NODOMULTA *);

int main()
{
    NODOMULTA *cabeza = NULL;
    INFOMULTA multa;
    int n, i;

    printf("Digite cantidad de multa: ");
    scanf("%d",&n);

    for(i=0; i<n; i++)
    {
        getchar();
        printf("Digite codigo: ");
        fgets(multa.codigo, sizeof(multa.codigo), stdin);
        *(multa.codigo + strcspn(multa.codigo, "\n")) = '\0';

        printf("Digite descripcion: ");
        fgets(multa.descripcion, sizeof(multa.descripcion), stdin);
        *(multa.descripcion + strcspn(multa.descripcion, "\n")) = '\0';

        printf("Digite condicion: ");
        scanf("%d",&multa.condicion);

        getchar();
        printf("Digite monto: ");
        scanf("%f",&multa.monto);

        crear_nodocabeza(multa,&cabeza);

    }
    salvar_multa(cabeza);
    ImprimirListadoMulta(cabeza);

    system("PAUSE");
    return 0;
}

void crear_nodocabeza(INFOMULTA multa, NODOMULTA **cabeza)
{
    NODOMULTA *pnuevo;
    pnuevo=(NODOMULTA *)malloc(sizeof(NODOMULTA));
    if(pnuevo == NULL)
    {
        printf("\nError creando nodo\n");
        return;
    }
    pnuevo->multa = multa;
    pnuevo->proximo = *cabeza;
    pnuevo->anterior = NULL;

    if(*cabeza!=NULL)
        (*cabeza)->anterior = pnuevo;

    *cabeza = pnuevo;
}
void ImprimirListadoMulta(NODOMULTA *cabeza)
{
    NODOMULTA *indice;
    int i=1;

    FILE *archivo;

    archivo = fopen("multa.dat","rb");
    if(archivo==NULL)
        return;

    while(feof(archivo))
        fread(&indice->multa,sizeof(INFOMULTA),1,archivo);

    fclose(archivo);

    printf("\n\nNo.\tCodigo\tDescripcion\t\tCondicion\t\tMonto\n");
    for(indice=cabeza; indice; indice=indice->proximo,i++)
    {
        printf("%d\t%s\t%s\t\t%d\t\t%.2f\n",i,
               indice->multa.codigo,
               indice->multa.descripcion,
               indice->multa.condicion,
               indice->multa.monto);
    }
}
void salvar_multa(NODOMULTA *cabeza)
{
    NODOMULTA *indice;

    FILE *archivo;

    archivo = fopen("multa.dat","a+b");
    if(archivo==NULL)
        return;

    for(indice=cabeza; indice!=NULL; indice=indice->proximo)
        fwrite(&indice->multa,sizeof(INFOMULTA),1,archivo);

    fclose(archivo);
}
