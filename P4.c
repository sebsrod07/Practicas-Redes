#include <stdio.h>


unsigned char calclog2(unsigned char numero)
{
 
    if (numero <= 1) return 1; 

    unsigned char exponente = 0;
    numero--; 

    while (numero > 0) {
        numero >>= 1; 
        exponente++;
    }

    return exponente;

}
void imprimirTabla(unsigned char bitsSR)
{
    printf("SR\tIP de Subred\tRango\t\t\t\tIP de Broadcast\t\tDG\n");
    for(unsigned char i=0;i<1<<bitsSR;i++)
    {
        printf("%d\t192.168.1.%d\t192.168.1.%d -> 192.168.1.%d\t192.168.1.%d\t\t192.168.1.%d\n", i,
        ((i)<<(8-bitsSR)), /*SR*/
        ((i)<<(8-bitsSR))+1, /*Inicio SR*/
        ((i)<<(8-bitsSR))|((0xff)>>bitsSR)-1,
        ((i)<<(8-bitsSR))|((0xff)>>bitsSR),
        ((i)<<(8-bitsSR))|((0xff)>>bitsSR)-1
        );
    }

}
void validarSubredes(unsigned char numSubredes)
{
    if(!(numSubredes>64 || numSubredes<0))
    {
        imprimirTabla(calclog2(numSubredes));     
    }
    else
    {
        printf("Tu numero de subredes es invalido");
    }
}
void validarHosts(unsigned char numeroHosts)
{
    if(!(numeroHosts<=2|| numeroHosts <0 || numeroHosts>128))
    {
        imprimirTabla(8-calclog2(numeroHosts));
    }
    else
    {
        printf("Tu numero de hosts es invalido");
    }

}


int main()
{
    unsigned char opc;
    printf("MENU DE CALCULADORA  DE SUBNETEO PARA CLASE C\n");
    scanf("%hhu",&opc);
    switch(opc)
    {
        case 1:
            printf("Ingrese el numero de subredes que desea: \n");
            scanf("%hhu", &opc);
            validarSubredes(opc);
            break;
        case 2:
            printf("Ingrese el numero de hosts utilizables deseados: \n");
            scanf("%hhu", &opc);
            opc=opc+2;
            validarHosts(opc);
            break;
        case 3:
            
        default:
            printf("Opcion no valida, intente de nuevo. \n");
            break;
    }
}