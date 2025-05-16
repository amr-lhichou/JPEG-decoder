#ifndef PPM_H_
#define PPM_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "lecteur_jpeg.h"


/*
 * Fonction: ecrire_bloc
 * Spec: Écrire un bloc 8x8 de pixels dans un fichier image (PPM ou PGM)
 *
 * @output: Fichier de sortie ouvert en mode binaire pour l'écriture
 * @bloc: Bloc 8x8 d'entiers non signés représentant les valeurs de pixels (après IDCT)
 *
 * @return: Rien
 *
 * Cette fonction écrit les valeurs du bloc dans le fichier de sortie. Elle est utilisée pour reconstituer l'image ligne par ligne.
 */
void ecrire_bloc(FILE* output, const uint16_t bloc[8][8]);

void ecrire_ligne_blocs(FILE *output, uint32_t blocs_horiz, uint8_t lignes_a_ecrire, Bloc_t ligne[], jpeg_image_t *img);

/*
 * Fonction: ecrire_ppm_pgm
 * Spec: Écrire un bloc 8x8 de pixels dans un fichier image au format PPM (couleur) ou PGM (niveaux de gris)
 *
 * @nom_fichier: Chaîne de caractères représentant le nom ou chemin du fichier de sortie
 * @img: Pointeur vers la structure jpeg_image_t, utilisée pour déterminer le type d’image (N&B ou couleur)
 * @bloc: Bloc 8x8 contenant les valeurs de pixels (sur 16 bits) à écrire
 *
 * @return: Nom du nouveau fichier génèrée
 *
 * Cette fonction écrit un bloc d’image décodé dans un fichier.
 * Si l’image contient une seule composante, elle génère un fichier PGM (niveaux de gris).
 * Si l’image contient trois composantes (YCbCr converties en RGB), elle écrit un fichier PPM.
 * Les valeurs du bloc sont éventuellement tronquées ou rééchelonnées à 8 bits avant écriture.
 */
FILE* ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img);
#endif