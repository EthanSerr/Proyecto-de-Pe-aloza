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
		char palabratemp[TAMTOKEN];
		char palabraclin[TAMTOKEN];
		while (fscanf_s(fp, "%s", palabratemp, TAMTOKEN-1) == 1)
		{
			int i = 0;
			while (palabratemp[i] != '\0')
			{
				int j = 0;
				int bandera = 0;

				while (palabratemp[i] != '\0' && bandera == 0)
				{
					char caracter = palabratemp[i];
					if (caracter == '.' || caracter == ';' || caracter == '(' || caracter == ')' || caracter == ' ' || caracter == ',' || caracter == '\n' || caracter == '\r' || caracter == '\t')
					{
						if (j > 0)
						{
							bandera = 1;
						}
						else
						{
							i++;
						}
					}
					else
					{
						if (caracter >= 'A' && caracter <= 'Z')
						{
							palabraclin[j] = tolower(caracter);
						}
						else
						{
							palabraclin[j] = caracter;
						}
						j++;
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
							iEstadisticas[med]++; enc = 1; 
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
						int apoyo;
						for (apoyo = iNumElementos; apoyo > emp; apoyo--)
						{
							strcpy_s(szPalabras[apoyo], szPalabras[apoyo - 1]);
							iEstadisticas[apoyo] = iEstadisticas[apoyo - 1];
						}
						strcpy_s(szPalabras[emp], palabraclin);
						iEstadisticas[emp] = 1;
						iNumElementos++;
					}
				}
			}
		}
		fclose(fp);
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
	iNumLista = 0;
	int i = 0;
	for (i; i < iNumSugeridas; i++)
	{
		if ((i == 0) || (strcmp(szPalabrasSugeridas[i], szPalabrasSugeridas[i - 1]) != 0))
		{
			int emp2 = 0;
			int fin2 = iNumElementos - 1;
			int enc2 = -1;

			while (emp2 <= fin2)
			{
				int med2 = (emp2 + fin2) / 2;
				int resultado = strcmp(szPalabrasSugeridas[i], szPalabras[med2]);
				if (resultado == 0)
				{
					enc2 = med2;
					break;
				}
				else if (resultado > 0) 
				{
					emp2 = med2 + 1; 
				}
				else 
				{
					fin2 = med2 - 1;
				}
			}

			if (enc2 != -1)
			{
				strcpy_s(szListaFinal[iNumLista], szPalabras[enc2]);
				iPeso[iNumLista] = iEstadisticas[enc2];
				iNumLista++;
			}
		}
	}
	int ola = 0;
	for (ola; ola < iNumLista - 1; ola++)
	{
		int adios = 0;
		for (adios; adios < iNumLista - 1 - ola; adios++)
		{
			if (iPeso[adios] < iPeso[adios + 1])
			{
				int petemp = iPeso[adios];
				iPeso[adios] = iPeso[adios + 1];
				iPeso[adios + 1] = petemp;
				char temporalll[TAMTOKEN];
				strcpy_s(temporalll, szListaFinal[adios]);
				strcpy_s(szListaFinal[adios], szListaFinal[adios + 1]);
				strcpy_s(szListaFinal[adios + 1], temporalll);
			}
		}
	}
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
    char abecedario[40] = "abcdefghijklmn\xf1opqrstuvwxyz\xe1\xe9\xed\xf3\xfa";
    int largoabecedario = strlen(abecedario);
    int a = 0;
	strcpy_s(szPalabrasSugeridas[iNumSugeridas++], szPalabraLeida);
    for (a; a < largo; a++)
    {
        int e = 0;
		int m = 0;
        for (m; m < largo; m++)
        {
            if (a != m)
            {
                bufferr[e++] = szPalabraLeida[m];
            }
        }
        bufferr[e] = '\0';
		if (strlen(bufferr) > 0)
		{
			strcpy_s(szPalabrasSugeridas[iNumSugeridas++], bufferr);
		}
    }
	int x = 0;
    for (x; x < (largo - 1); x++)
    {
        strcpy_s(bufferr, szPalabraLeida);
        char recipiente = bufferr[x];
        bufferr[x] = bufferr[x + 1];
        bufferr[x + 1] = recipiente;
        strcpy_s(szPalabrasSugeridas[iNumSugeridas++],bufferr);
    }
	int y = 0;
    for (y; y < largo; y++)
    {
		int o = 0;
        for (o; o < largoabecedario; o++)
        {
            strcpy_s(bufferr, szPalabraLeida);
            bufferr[y] = abecedario[o];
            strcpy_s(szPalabrasSugeridas[iNumSugeridas++],bufferr);
        }
    }
	int l = 0;
    for (l; l <= largo; l++)
    {
		int o = 0;
        for (o; o < largoabecedario; o++)
        {
            int u = 0;
            int aa = 0;
            while (aa < l) bufferr[u++] = szPalabraLeida[aa++];
            bufferr[u++] = abecedario[o];
            while (aa < largo) bufferr[u++] = szPalabraLeida[aa++];
            bufferr[u] = '\0';
            strcpy_s(szPalabrasSugeridas[iNumSugeridas++], bufferr);
        }
    }
	int q = 0;
    for (q; q < iNumSugeridas - 1; q++)
    {
		int bb = 0;
        for (bb; bb < iNumSugeridas - q - 1; bb++)
        {
            if (strcmp(szPalabrasSugeridas[bb], szPalabrasSugeridas[bb + 1]) > 0)
            {
                char auxiliar[TAMTOKEN];
                strcpy_s(auxiliar, szPalabrasSugeridas[bb]);
                strcpy_s(szPalabrasSugeridas[bb], szPalabrasSugeridas[bb + 1]);
                strcpy_s(szPalabrasSugeridas[bb + 1], auxiliar);
            }
        }
    }
}
