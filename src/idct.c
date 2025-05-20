#include "../include/idct.h"
#include <math.h>


/**
 * Applique la DCT inverse sur un bloc 8×8 de fréquences,
 * pour retrouver un bloc spatial avec des valeurs proches des pixels.
 */
void applique_idct(const int16_t freq_bloc[8][8], int16_t spatial_bloc[8][8]) {
    double somme;
    double alpha_u;
    double alpha_v;
    double Fuv;
    double cos_i;
    double cos_j;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++) {
            somme = 0.0;

            for (int u = 0; u < 8; u++) {
                for (int v = 0; v < 8; v++) {
                    alpha_u = (u == 0) ? 1.0 / sqrt(2.0) : 1.0;
                    alpha_v = (v == 0) ? 1.0 / sqrt(2.0) : 1.0;
                    Fuv = (double) freq_bloc[u][v];

                    cos_i = cos((2 * i + 1) * u * M_PI / 16.0);
                    cos_j = cos((2 * j + 1) * v * M_PI / 16.0);

                    somme += alpha_u * alpha_v * Fuv * cos_i * cos_j;
                }
            }

            somme *= 0.25;  // facteur de normalisation
            spatial_bloc[i][j] = (uint16_t) round(somme + 128);
        }
    }
}