#ifndef ZIGZAG_H_
#define ZIGZAG_H_

#include <stdint.h>

/** 
*
* Cette fonction réordonne le vecteur 1D en 8x8 (zigzag)
* @param input vecteur 1D (coefficients en zigzag)
* @param bloc matrice 8x8 remplie par les coefficient de input en ordre naturel
*
*/
void inverse_zigzag(int16_t input[64], int16_t bloc[8][8]);

#endif