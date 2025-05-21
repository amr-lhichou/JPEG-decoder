#include "idct_rapide.h"
#include <math.h>

// Constantes trigonométriques avec plus de précision
#define C2  0.9238795325112867  // cos(pi/8)
#define C4  0.7071067811865476  // cos(pi/4)
#define C6  0.3826834323650898  // cos(3pi/8)
#define S2  0.3826834323650898  // sin(pi/8)
#define S6  0.9238795325112867  // sin(3pi/8)

/**
 * Implémentation de l'IDCT rapide 1D (8 éléments).
 * Algorithme basé sur la factorisation de Loeffler.
 */
void idct_1d(const int32_t in[8], int32_t out[8]) {
    // Étape 1 : récupération des coefficients d'entrée
    double F0 = (double)in[0];
    double F1 = (double)in[1];
    double F2 = (double)in[2];
    double F3 = (double)in[3];
    double F4 = (double)in[4];
    double F5 = (double)in[5];
    double F6 = (double)in[6];
    double F7 = (double)in[7];

    // Partie paire : calculs intermédiaires
    double s0 = (F0 + F4) / C4;
    double s1 = (F0 - F4) / C4;
    double s2 = (F2 * C6 - F6 * C2) / (C6*C6 + C2*C2);
    double s3 = (F2 * C2 + F6 * C6) / (C6*C6 + C2*C2);

    double a0 = (s0 + s3) / 2.0;
    double a3 = (s0 - s3) / 2.0;
    double a1 = (s1 + s2) / 2.0;
    double a2 = (s1 - s2) / 2.0;

    // Partie impaire : rotation inverse sur F1/F3
    double b0 = F1 * C2 - F3 * S2;
    double b1 = F3 * C2 + F1 * S2;

    // Rotation inverse sur F5/F7
    double b3 = F5 * C6 - F7 * S6;
    double b2 = F7 * C6 + F5 * S6;

    double a4 = (b0 + b3) / 2.0;
    double a7 = (b0 - b3) / 2.0;
    double a5 = (b1 + b2) / 2.0;
    double a6 = (b1 - b2) / 2.0;

    // Étape finale : recombinaison pour obtenir les 8 échantillons de sortie
    out[0] = (int32_t)round((a0 + a7) / 2.0);
    out[1] = (int32_t)round((a1 + a6) / 2.0);
    out[2] = (int32_t)round((a2 + a5) / 2.0);
    out[3] = (int32_t)round((a3 + a4) / 2.0);
    out[4] = (int32_t)round((a3 - a4) / 2.0);
    out[5] = (int32_t)round((a2 - a5) / 2.0);
    out[6] = (int32_t)round((a1 - a6) / 2.0);
    out[7] = (int32_t)round((a0 - a7) / 2.0);
}

/**
 * Implémentation de l'IDCT rapide 2D sur un bloc 8x8.
 * On applique l'IDCT rapide 1D sur chaque ligne, puis sur chaque colonne.
 */
 void idct_2d(const int32_t bloc_freq[8][8], int16_t bloc_image[8][8]) {
    int32_t temp[8][8];
    int32_t colonne_in[8], colonne_out[8];
    int val;

    // IDCT sur les lignes
    for (int i = 0; i < 8; i++) {
        idct_1d(bloc_freq[i], temp[i]);
    }

    // IDCT sur les colonnes
    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < 8; i++) {
            colonne_in[i] = temp[i][j];
        }

        idct_1d(colonne_in, colonne_out);

        // Décalage + clamp dans [0,255]
        for (int i = 0; i < 8; i++) {
            val = colonne_out[i] + 128;

            if (val < 0) val = 0;
            if (val > 255) val = 255;

            bloc_image[i][j] = (uint8_t)val;
        }
    }
}