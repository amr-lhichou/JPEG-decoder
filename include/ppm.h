#ifndef PPM_H_
#define PPM_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "lecteur_jpeg.h"

/*
 * Fonction: ecrire_ligne_blocs
 * Spec: Écrire une ligne de blocs d'une image dans un fichier (PGM ou PPM), ligne par ligne
 *
 * @output: Pointeur vers le fichier de sortie ouvert en mode binaire
 * @blocs_horiz: Nombre de blocs horizontaux dans la ligne
 * @lignes_a_ecrire: Nombre de lignes de pixels à écrire (généralement entre 1 et 8)
 * @v1: Facteur vertical de la composante Y
 * @h1: Facteur horizontal de la composante Y
 * @ligne: Tableau contenant les blocs à écrire, organisés en lignes [v1×8][h1×8]
 * @img: Pointeur vers la structure jpeg_image_t pour connaître le type de l’image (PGM ou PPM)
 *
 * @return: Rien
 *
 * Cette fonction parcourt une ligne de blocs et écrit les pixels correspondants dans le fichier de sortie.
 * Elle respecte le format de l’image (PGM pour niveaux de gris, PPM pour couleur) et gère l’écriture
 * ligne par ligne dans chaque bloc, en tenant compte de la taille réelle de l’image.
 */
void ecrire_ligne_blocs(FILE* output, uint32_t blocs_horiz, uint8_t lignes_a_ecrire, uint8_t v1, uint8_t h1, uint32_t ligne[][v1 *8][h1*8], jpeg_image_t *img);

/*
 * Fonction: ecrire_ppm_pgm
 * Spec: Ouvrir un fichier de sortie et y écrire l'en-tête d'une image PPM ou PGM,
 *       en fonction du nombre de composantes de l’image JPEG
 *
 * @nom_fichier: Chaîne représentant le nom (ou chemin) du fichier à créer
 * @img: Pointeur vers la structure jpeg_image_t contenant les informations de l’image (largeur, hauteur, nb composantes)
 *
 * @return: Un pointeur vers le fichier ouvert en écriture binaire, ou NULL en cas d’échec
 *
 * Cette fonction :
 * - ouvre le fichier en mode binaire,
 * - écrit un en-tête PGM (format P5) si l’image est en niveaux de gris (1 composante),
 * - ou un en-tête PPM (format P6) si l’image est en couleur (3 composantes),
 * - retourne le pointeur vers le fichier pour l’écriture des données pixel à suivre.
 */
FILE* ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img);
#endif