#ifndef UPSAMPLING_H_
#define UPSAMPLING_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "lecteur_jpeg.h"


/*
 * Fonction: sous_echantillonage
 * Spec: Détermine si l'image utilise un sous-échantillonnage valide des composantes Cb et Cr
 *
 * @img: Pointeur vers la structure jpeg_image_t décrivant l'image
 *
 * @return: true si un sous-échantillonnage est détecté, false sinon
 *
 * Cette fonction vérifie les facteurs horizontaux et verticaux (H et V)
 * des composantes Y, Cb et Cr pour déterminer si un sous-échantillonnage est valide (ou s'il n'y a pas, donc pour les images grises)
 */
bool sous_echantillonage_valide(jpeg_image_t *img);

/*
 * Fonction: upsample_composante
 * Spec: Appliquer le sur-échantillonnage (up-sampling) sur une composante (Cb ou Cr)
 *       pour adapter sa résolution à celle de la luminance (Y)
 *
 * @in: Tableau d’entrée contenant les blocs Cb ou Cr sous-échantillonnés [nb_blocs][8][8]
 * @out: Tableau de sortie dans lequel seront stockés les blocs sur-échantillonnés [nb_blocs][8][8]
 * @hY: Facteur horizontal de la composante Y (luminance)
 * @vY: Facteur vertical de la composante Y (luminance)
 * @h: Facteur horizontal de la composante actuelle (Cb ou Cr)
 * @v: Facteur vertical de la composante actuelle (Cb ou Cr)
 *
 * @return: Rien
 *
 * Cette fonction interpole les blocs de la composante chroma (Cb ou Cr)
 * pour obtenir le même nombre de blocs que la luminance, en fonction des ratios H/V.
 * Elle est utilisée en présence d’un sous-échantillonnage.
 */
void upsample_composante(uint8_t in[][8][8], uint8_t out[][8][8],int hY, int vY, int h, int v);
#endif