#include "decoder_outils.h"
#include <stdint.h>
#include <math.h> 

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
void inverse_zigzag(int16_t input[64], int16_t bloc[8][8]) {
    for (int i = 0; i < 64; i++) {
        int ligne = zigzag_order[i][0];
        int colonne = zigzag_order[i][1];
        bloc[ligne][colonne] = input[i];
    }
}

/**
 * Applique la DCT inverse sur un bloc 8×8 de fréquences,
 * pour retrouver un bloc spatial avec des valeurs proches des pixels.
 */
void applique_idct(const int16_t freq_bloc[8][8], int16_t spatial_bloc[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            double somme = 0.0;

            for (int u = 0; u < 8; u++) {
                for (int v = 0; v < 8; v++) {
                    double alpha_u = (u == 0) ? 1.0 / sqrt(2.0) : 1.0;
                    double alpha_v = (v == 0) ? 1.0 / sqrt(2.0) : 1.0;
                    double Fuv = (double) freq_bloc[u][v];

                    double cos_i = cos((2 * i + 1) * u * M_PI / 16.0);
                    double cos_j = cos((2 * j + 1) * v * M_PI / 16.0);

                    somme += alpha_u * alpha_v * Fuv * cos_i * cos_j;
                }
            }

            somme *= 0.25;  // facteur de normalisation
            spatial_bloc[i][j] = (int16_t) round(somme);
        }
    }
}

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


Bloc_t *creer_bloc(uint16_t bloc[8][8]){
    Bloc_t *cel = malloc(sizeof(Bloc_t));
    memcpy(cel->bloc, bloc, sizeof(uint16_t) * 8 * 8);
    cel->suiv = NULL;
    return cel;
}

void init_pixels(Pixels_t *pixels){
    pixels->tete = NULL;
    pixels->queue = NULL;
}

void ajout_en_tete_pix(Pixels_t *pixels, uint16_t bloc[8][8]){
    if (pixels == NULL)
        return;
    if (pixels->tete == NULL)
    {
        pixels->tete = creer_bloc(bloc);
        pixels->queue = NULL;
        return;
    }
    Bloc_t *nouv = creer_bloc(bloc);
    nouv->suiv = pixels->tete;
    pixels->tete = nouv;
    return;
}

void ajout_en_queue_pix(Pixels_t *pixels, uint16_t bloc[8][8]){
    if (pixels == NULL)
        return;
    if (pixels->queue == NULL){
        pixels->queue = creer_bloc(bloc);
        pixels->tete = pixels->queue;
        return;
    }
    Bloc_t *nouv = creer_bloc(bloc);
    pixels->queue->suiv = nouv;
    pixels->queue = nouv;
    return;
}
