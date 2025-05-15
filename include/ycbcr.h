#ifndef YCBCR_H_
#define YCBCR_H_

#include <stdint.h>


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


#endif