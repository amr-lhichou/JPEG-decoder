#ifndef DEQUANTIFICATION_H_
#define DEQUANTIFICATION_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    bool definie; // precise si le tableau est definie ou pas
    uint16_t vals[64]; // contient les valeurs de table de quantification
} quant_table_t;

/* 
* Une Cellule qui contient un bloc, et un pointeur pour le bloc suivant
*/

typedef uint16_t Bloc_t[8][8];


/**
* applique la déquantification d'un bloc 8x8 
*
* Cette fonction multiplie chaque coefficient du bloc par le coefficient de la matrice
* de quantification directement sur le bloc fourni 
* @param bloc bloc à 8x8 à déquantifier
* @param quant_table matrice de quantification JPEG (fournie)
*
*/
void dequantifie_bloc(int16_t bloc[64], uint16_t quant_table[64]);

#endif