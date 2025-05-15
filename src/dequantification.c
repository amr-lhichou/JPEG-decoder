#include "../include/dequantification.h"


/**
 * Applique la déquantification à un bloc 8×8 :
 * on multiplie chaque coefficient par la valeur correspondante
 * dans la table de quantification.
 */
void dequantifie_bloc(int16_t bloc[8][8], const uint8_t quant_table[8][8]) {
    for (int ligne = 0; ligne < 8; ligne++) {
        for (int colonne = 0; colonne < 8; colonne++) {
            bloc[ligne][colonne] *= quant_table[ligne][colonne];
        }
    }
}