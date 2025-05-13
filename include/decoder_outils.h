#ifndef DECODER_OUTILS_H
#define DECODER_OUTILS_H

#define M_PI 3.14159

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    bool definie; // precise si le tableau est definie ou pas
    uint8_t vals[64]; // contient les valeurs de table de quantification
} quant_table_t;

 
/**
* applique la déquantification d'un bloc 8x8 
*
* Cette fonction multiplie chaque coefficient du bloc par le coefficient de la matrice
* de quantification directement sur le bloc fourni 
* @param bloc bloc à 8x8 à déquantifier
* @param quant_table matrice de quantification JPEG (fournie)
*
*/
void dequantifie_bloc(int16_t bloc[8][8], const uint8_t quant_table[8][8]);


/** 
*
* Cette fonction réordonne le vecteur 1D en 8x8 (zigzag)
* @param input vecteur 1D (coefficients en zigzag)
* @param bloc matrice 8x8 remplie par les coefficient de input en ordre naturel
*
*/
void inverse_zigzag(int16_t input[64], int16_t bloc[8][8]);
  
/** 
*
* Cette fonction prend un bloc de fréquences (coeff DCT) et calcule le bloc spatial correspondant (valeurs proches des pixels , mais centrées autour de 0)
* @param freq_bloc le bloc des coeff DCT en entrée 8x8
* @param spatial_bloc matrice spatiale 8x8 valeurs de sortie
*
*/

void applique_idct(const int16_t freq_bloc[8][8],int16_t spatial_bloc[8][8]);
/**
 * convertit un pixel YCbCr en RGB (dans l'espace 8 bits par composante)
 * les valeurs RGB résultantes sont saturées entre 0 et 255
 * @param y composante de luminance
 * @param cb composante de chrominance bleue
 * @param cr composante de chrominance rouge 
 * @param r  pointeur où stocker la composante rouge
 * @param g  pointeur où stocker la composante verte
 * @param b  pointeur où stocker la composante bleue
 */

void ycbcr_vers_rgb(uint8_t y,uint8_t cb,uint8_t cr,
               uint8_t *r,uint8_t *g,uint8_t *b);




#endif //DECODER_OUTILS_H
