#include "../include/zigzag.h"


/**
 * Tableau contenant l’ordre zigzag JPEG standard.
 * Chaque entrée indique où (ligne, colonne) placer un coefficient
 * à partir du vecteur 1D d’entrée.
 */
static const uint8_t zigzag_order[64][2] = {
    {0,0},{0,1},{1,0},{2,0},{1,1},{0,2},{0,3},{1,2},
    {2,1},{3,0},{4,0},{3,1},{2,2},{1,3},{0,4},{0,5},
    {1,4},{2,3},{3,2},{4,1},{5,0},{6,0},{5,1},{4,2},
    {3,3},{2,4},{1,5},{0,6},{0,7},{1,6},{2,5},{3,4},
    {4,3},{5,2},{6,1},{7,0},{7,1},{6,2},{5,3},{4,4},
    {3,5},{2,6},{1,7},{2,7},{3,6},{4,5},{5,4},{6,3},
    {7,2},{7,3},{6,4},{5,5},{4,6},{3,7},{4,7},{5,6},
    {6,5},{7,4},{7,5},{6,6},{5,7},{6,7},{7,6},{7,7}
};

/**
 * Réordonne un vecteur 1D de 64 coefficients en bloc 8x8
 * selon l’ordre inverse du zigzag JPEG.
 */
void inverse_zigzag(int16_t input[64], int32_t bloc[8][8]) {
    for (int i = 0; i < 64; i++) {
        int ligne = zigzag_order[i][0];
        int colonne = zigzag_order[i][1];
        bloc[ligne][colonne] = input[i];
    }
}