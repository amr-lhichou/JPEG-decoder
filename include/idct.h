#ifndef IDCT_H_
#define IDCT_H_

#define M_PI 3.1415926535

#include <stdint.h>


/** 
*
* Cette fonction prend un bloc de fréquences (coeff DCT) et calcule le bloc spatial correspondant (valeurs proches des pixels , mais centrées autour de 0)
* @param freq_bloc le bloc des coeff DCT en entrée 8x8
* @param spatial_bloc matrice spatiale 8x8 valeurs de sortie
*
*/

void applique_idct(const int32_t freq_bloc[8][8], int16_t spatial_bloc[8][8]);


#endif