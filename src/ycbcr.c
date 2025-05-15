#include "../include/ycbcr.h"
#include <math.h>


/**
 * Convertit un pixel YCbCr en un pixel RGB (8 bits par composante).
 * Les valeurs RGB sont clampées dans l’intervalle [0, 255].
 */
void ycbcr_vers_rgb(uint8_t y, uint8_t cb, uint8_t cr,
                    uint8_t *r, uint8_t *g, uint8_t *b) {
    double Y  = (double) y;
    double Cb = (double) cb - 128.0;
    double Cr = (double) cr - 128.0;

    double R = Y + 1.402 * Cr;
    double G = Y - 0.344136 * Cb - 0.714136 * Cr;
    double B = Y + 1.772 * Cb;

    // Clamp dans [0, 255]
    if (R < 0) R = 0; else if (R > 255) R = 255;
    if (G < 0) G = 0; else if (G > 255) G = 255;
    if (B < 0) B = 0; else if (B > 255) B = 255;

    // Écriture dans les variables pointées
    *r = (uint8_t) round(R);
    *g = (uint8_t) round(G);
    *b = (uint8_t) round(B);
}