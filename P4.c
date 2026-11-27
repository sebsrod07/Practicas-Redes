
#include <stdio.h>
#include <stdbool.h>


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
void validaCombinacion(unsigned char numHosts, unsigned char numSubredes)
{
    /*calclog2(num) => regresa el nuumero de bits necesarios para obtener el numero deseado*/
    if(!(calclog2(numHosts)+calclog2(numSubredes)<=8))
    {
        printf("El valor de hosts y subredes no es  valido");
        printf("Bits necesarios de HOSTS: %d\n", calclog2(numHosts));
        printf("Bits necesarios de SUBRED: %d\n", calclog2(numSubredes));
    }
    else
    {
        printf("Bits necesarios de HOSTS: %d\n", calclog2(numHosts));
        printf("Bits necesarios de SUBRED: %d\n", calclog2(numSubredes));
        if(calclog2(numSubredes)+calclog2(numHosts)==8)
        {
            imprimirTabla(calclog2(numSubredes));
        }
        else
        {
            imprimirTabla(calclog2(numSubredes)+(8-calclog2(numSubredes)-calclog2(numHosts)));
        }
    }
}

int main()
{
    bool f=true;
    while(f)
    {
        unsigned char opc;
        printf("\n=====================================\n");
        printf("1.- Subredes Necesarias.\n");
        printf("2.- Hosts necesarios.\n");
        printf("3.- Host y Subredes Necesarias.\n");
        printf("4.- Salir.\n");
        printf("=====================================\n");
        printf("Ingrese una opcion: ");
        scanf("%hhu",&opc);
        switch(opc)
        {
            case 1:
                printf("Ingrese el numero de subredes que desea: \n");
                scanf("%hhu", &opc);
                validarSubredes(opc);
                f=true;
                break;
            case 2:
                printf("Ingrese el numero de hosts utilizables deseados: \n");
                scanf("%hhu", &opc);
                opc=opc+2;
                validarHosts(opc);
                f=true;
                break;
            case 3:
            {
                unsigned int tempSR;
                unsigned char numH, numSR;
                printf("Ingrese el numero de hosts utilizables deseados:\n");
                scanf("%u", &numH);
                numH = (unsigned char)(numH + 2);
                printf("Ingrese el numero de subredes que desea:\n");
                scanf("%u", &tempSR);
                numSR = (unsigned char)tempSR;
                validaCombinacion(numH, numSR);
                f=true;
                break;

            }
            case 4:
                f=false;
                break;
                
            default:
                printf("Opcion no valida, intente de nuevo. \n");
                break;
        }
    }
    
}