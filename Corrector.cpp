/*****************************************************************************************************************
	UNIVERSIDAD NACIONAL AUTONOMA DE MEXICO
	FACULTAD DE ESTUDIOS SUPERIORES -ARAGON-

	Computadoras y programacion.
	Ethan Roman Serrano Ramirez 323063142

	Quiso decir: Programa principal de la aplicacion de la distancia de Levenstein.

******************************************************************************************************************/


#include "stdafx.h"
#include <string.h>
#include "corrector.h"
#include <stdio.h>
#include <ctype.h>
//Funciones publicas del proyecto
/*****************************************************************************************************************
	DICCIONARIO: Esta funcion crea el diccionario completo
	char *	szNombre				:	Nombre del archivo de donde se sacaran las palabras del diccionario
	char	szPalabras[][TAMTOKEN]	:	Arreglo con las palabras completas del diccionario
	int		iEstadisticas[]			:	Arreglo con el numero de veces que aparecen las palabras en el diccionario
	int &	iNumElementos			:	Numero de elementos en el diccionario
******************************************************************************************************************/
void	Diccionario(char* szNombre, char szPalabras[][TAMTOKEN], int iEstadisticas[], int& iNumElementos)
{
    iNumElementos = 0;
    FILE* fp;
    if (fopen_s(&fp, szNombre, "r") == 0)
    {
        if (fp != NULL)
        {
            char palabratemp[TAMTOKEN];
            char palabraclin[TAMTOKEN];
            while (fscanf_s(fp, "%s", palabratemp, 49) == 1)
            {
                int i = 0;
                while (palabratemp[i] != '\0')
                {
                    int j = 0;
                    int bandera = 0;
                    while (palabratemp[i] != '\0' && bandera == 0)
                    {
                        char caracter = palabratemp[i];
                        if (caracter == '!' || caracter == ';' || caracter == '$' || caracter == '&' || caracter == ' ' || caracter == '"' || caracter == '\n' || caracter == '\r' || caracter == '\t')
                        {
                            if (j > 0)
                            {
                                bandera = 1;
                            }
                            else
                            {
                                palabraclin[j] = caracter;
                                j++;
                                i++;
                                bandera = 1;
                            }
                        }
                        else if ((caracter >= 'a' && caracter <= 'z') || (caracter >= 'A' && caracter <= 'Z') || (caracter >= 128 && caracter <= 255))
                        {
                            if (caracter >= 'A' && caracter <= 'Z')
                            {
                                palabraclin[j] = islower(caracter);
                            }
                            else
                            {
                                palabraclin[j] = caracter;
                            }
                            j++;
                            i++;
                        }
                        else
                        {
                            i++;
                        }
                    }
                    palabraclin[j] = '\0';
                    if (strlen(palabraclin) > 0)
                    {
                        int emp = 0;
                        int fin = iNumElementos - 1;
                        int med = 0;
                        int enc = 0;
                        while (emp <= fin)
                        {
                            med = (emp + fin) / 2;
                            int res = strcmp(palabraclin, szPalabras[med]);
                            if (res == 0)
                            {
                                iEstadisticas[med]++;
                                enc = 1;
                                break;
                            }
                            else if (res > 0)
                            {
                                emp = med + 1;
                            }
                            else
                            {
                                fin = med - 1;
                            }
                        }
                        if (enc == 0)
                        {
                            for (int apoyo = iNumElementos; apoyo > emp; apoyo--)
                            {
                                strcpy(szPalabras[apoyo], szPalabras[apoyo - 1]);
                                iEstadisticas[apoyo] = iEstadisticas[apoyo - 1];
                            }
                            strcpy(szPalabras[emp], palabraclin);
                            iEstadisticas[emp] = 1;
                            iNumElementos++;
                        }
                    }
                }
            }
            fclose(fp);
        }
    }
}

/*****************************************************************************************************************
	ListaCandidatas: Esta funcion recupera desde el diccionario las palabras validas y su peso
	Regresa las palabras ordenadas por su peso
	char	szPalabrasSugeridas[][TAMTOKEN],	//Lista de palabras clonadas
	int		iNumSugeridas,						//Lista de palabras clonadas
	char	szPalabras[][TAMTOKEN],				//Lista de palabras del diccionario
	int		iEstadisticas[],					//Lista de las frecuencias de las palabras
	int		iNumElementos,						//Numero de elementos en el diccionario
	char	szListaFinal[][TAMTOKEN],			//Lista final de palabras a sugerir
	int		iPeso[],							//Peso de las palabras en la lista final
	int &	iNumLista)							//Numero de elementos en la szListaFinal
******************************************************************************************************************/
void	ListaCandidatas		(
	char	szPalabrasSugeridas[][TAMTOKEN],	//Lista de palabras clonadas
	int		iNumSugeridas,						//Lista de palabras clonadas
	char	szPalabras[][TAMTOKEN],				//Lista de palabras del diccionario
	int		iEstadisticas[],					//Lista de las frecuencias de las palabras
	int		iNumElementos,						//Numero de elementos en el diccionario
	char	szListaFinal[][TAMTOKEN],			//Lista final de palabras a sugerir
	int		iPeso[],							//Peso de las palabras en la lista final
	int &	iNumLista)							//Numero de elementos en la szListaFinal
{

	//Sustituya estas lineas por su c�digo
	strcpy(szListaFinal[0], szPalabrasSugeridas[ 0] ); //la palabra candidata
	iPeso[0] = iEstadisticas[0];			// el peso de la palabra candidata
	
	iNumLista = 1;							//Una sola palabra candidata
}

/*****************************************************************************************************************
	ClonaPalabras: toma una palabra y obtiene todas las combinaciones y permutaciones requeridas por el metodo
	char *	szPalabraLeida,						// Palabra a clonar
	char	szPalabrasSugeridas[][TAMTOKEN], 	//Lista de palabras clonadas
	int &	iNumSugeridas)						//Numero de elementos en la lista
******************************************************************************************************************/
void	ClonaPalabras(
	char *	szPalabraLeida,						// Palabra a clonar
	char	szPalabrasSugeridas[][TAMTOKEN], 	//Lista de palabras clonadas
	int &	iNumSugeridas)						//Numero de elementos en la lista
{
    iNumSugeridas = 0;
    int largo = strlen(szPalabraLeida);
    char bufferr[TAMTOKEN];
    char abecedario[40] = "abcdefghijklmnñopqrstuvwxyzáéíóú";
    char largoabecedario = strlen(abecedario);
    int a = 0;
    for (a; a < largo; a++)
    {
        int e = 0;
        for (int i = 0; i < largo; i++)
        {
            if (a != i)
            {
                bufferr[e++] = szPalabraLeida[i];
            }
        }
        bufferr[e] = '\0';
        strcpy(szPalabrasSugeridas[iNumSugeridas++],bufferr);
    }
    for (int i = 0; i < (largo - 1); i++)
    {
        strcpy(bufferr, szPalabraLeida);
        char recipiente = bufferr[i];
        bufferr[i] = bufferr[i + 1];
        bufferr[i + 1] = recipiente;
        strcpy(szPalabrasSugeridas[iNumSugeridas++],bufferr);
    }
    for (int i = 0; i < largo; i++)
    {
        for (int o = 0; o < largoabecedario; o++)
        {
            strcpy(bufferr, szPalabraLeida);
            bufferr[i] = abecedario[o];
            if (strcmp(bufferr, szPalabraLeida) != 0)
            {
                strcpy(szPalabrasSugeridas[iNumSugeridas++],bufferr);
            }
        }
    }
    for (int i = 0; i <= largo; i++)
    {
        for (int o= 0; o < largoabecedario; o++)
        {
            int u = 0;
            int aa = 0;
            while (aa < i) bufferr[u++] = szPalabraLeida[aa++];
            bufferr[u++] = abecedario[o];
            while (aa < largo) bufferr[u++] = szPalabraLeida[aa++];
            bufferr[u] = '\0';
            strcpy(szPalabrasSugeridas[iNumSugeridas++], bufferr);
        }
    }
    for (int i = 0; i < iNumSugeridas - 1; i++)
    {
        for (int bb = 0; bb < iNumSugeridas - i - 1; bb++)
        {
            if (strcmp(szPalabrasSugeridas[bb], szPalabrasSugeridas[bb + 1]) > 0)
            {
                char auxiliar[TAMTOKEN];
                strcpy(auxiliar, szPalabrasSugeridas[bb]);
                strcpy(szPalabrasSugeridas[bb], szPalabrasSugeridas[bb + 1]);
                strcpy(szPalabrasSugeridas[bb + 1], auxiliar);
            }
        }
    }
}
