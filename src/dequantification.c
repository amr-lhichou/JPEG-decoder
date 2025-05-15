#include "../include/dequantification.h"


/**
 * Applique la déquantification à un bloc 1D de taille 64 :
 * on multiplie chaque coefficient par la valeur correspondante
 * dans la table de quantification.
 */
void dequantifie_bloc(int16_t bloc[64], uint16_t quant_table[64]) {
    for (int i = 0; i < 64; i++) {
            bloc[i] *= quant_table[i];
    }
}