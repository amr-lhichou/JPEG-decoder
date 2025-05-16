#ifndef IDCT_RAPIDE_H
#define IDCT_RAPIDE_H

#include <stdint.h>

/**
 * Applique l'IDCT rapide (transformée en cosinus discrète inverse)
 * sur un vecteur de 8 coefficients fréquentiels et renvoie un vecteur
 * de 8 valeurs spatiales (valeurs proches des pixels centrées autour de 0).
 *
 * Cette fonction utilise l'algorithme factorisé type Loeffler
 * pour réduire le nombre d'opérations.
 *
 * @param in  tableau de 8 entiers (coefficients de fréquence)
 * @param out tableau de 8 entiers à remplir (résultat dans le domaine spatial)
 */
void idct_1d(const int32_t in[8], int32_t out[8]);

/**
 * Applique l'IDCT rapide 2D sur un bloc 8x8 de coefficients DCT.
 *
 * La transformée inverse est réalisée ligne par ligne, puis colonne par colonne.
 * Le résultat est un bloc 8x8 contenant des valeurs proches des pixels,
 * centrées autour de 0.
 *
 * @param bloc_freq  matrice 8x8 d'entrée (coefficients de fréquence)
 * @param bloc_pix   matrice 8x8 de sortie (valeurs spatiales reconstruites)
 */
void idct_2d(const int32_t bloc_freq[8][8], int16_t bloc_pix[8][8]);

#endif // IDCT_RAPIDE_H