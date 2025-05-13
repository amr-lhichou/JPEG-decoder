#ifndef DECODER_OUTILS_H
#define DECODER_OUTILS_H

#define M_PI 3.14159

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    bool definie; // precise si le tableau est definie ou pas
    uint8_t vals[64]; // contient les valeurs de table de quantification
} quant_table_t;

/* 
* Une Cellule qui contient un bloc, et un pointeur pour le bloc suivant
*/
struct Bloc
{
    uint16_t bloc[8][8];
    struct Bloc *suiv;
};

typedef struct Bloc Bloc_t;

/*
 * Une liste chainée, contient le premier bloc de pixels et le dernier bloc;
 * On utilise souvent le dernier bloc pour ajouter des blocs à la fin de la liste,
 * pour conserver l'ordre des pixels
 */
typedef struct {
    Bloc_t *tete;
    Bloc_t *queue;
} Pixels_t;


/*
 * Fonction: creer_bloc
 * Spec: Créer un nouveau bloc de pixels à partir d'un tableau 8x8 dynamique
 *
 * @bloc: Tableau dynamique 8x8 (uint16_t**) contenant les valeurs à copier
 *
 * @return: Un pointeur vers un Bloc_t nouvellement alloué contenant les données du bloc
 */
Bloc_t *creer_bloc(uint16_t bloc[8][8]);

/*
 * Fonction: init_pixels
 * Spec: Initialiser une structure Pixels_t vide
 *
 * @pixels: Pointeur vers la structure Pixels_t à initialiser
 *
 * @return: Rien
 */
void init_pixels(Pixels_t *pixels);

/*
 * Fonction: ajout_en_tete_pix
 * Spec: Ajouter un bloc de pixels au début de la liste Pixels_t
 *
 * @pixels: Pointeur vers la liste chaînée Pixels_t
 * @bloc: Tableau dynamique 8x8 (uint16_t**) contenant les valeurs à insérer
 *
 * @return: Rien
 */
void ajout_en_tete_pix(Pixels_t *pixels, uint16_t bloc[8][8]);

/*
 * Fonction: ajout_en_queue_pix
 * Spec: Ajouter un bloc de pixels à la fin de la liste Pixels_t
 *
 * @pixels: Pointeur vers la liste chaînée Pixels_t
 * @bloc: Tableau dynamique 8x8 (uint16_t**) contenant les valeurs à insérer
 *
 * @return: Rien
 */
void ajout_en_queue_pix(Pixels_t *pixels, uint16_t bloc[8][8]);

 
/**
* applique la déquantification d'un bloc 8x8 
*
* Cette fonction multiplie chaque coefficient du bloc par le coefficient de la matrice
* de quantification directement sur le bloc fourni 
* @param bloc bloc à 8x8 à déquantifier
* @param quant_table matrice de quantification JPEG (fournie)
*
*/
void dequantifie_bloc(int16_t bloc[8][8], const uint8_t quant_table[8][8]);


/** 
*
* Cette fonction réordonne le vecteur 1D en 8x8 (zigzag)
* @param input vecteur 1D (coefficients en zigzag)
* @param bloc matrice 8x8 remplie par les coefficient de input en ordre naturel
*
*/
void inverse_zigzag(int16_t input[64], int16_t bloc[8][8]);
  
/** 
*
* Cette fonction prend un bloc de fréquences (coeff DCT) et calcule le bloc spatial correspondant (valeurs proches des pixels , mais centrées autour de 0)
* @param freq_bloc le bloc des coeff DCT en entrée 8x8
* @param spatial_bloc matrice spatiale 8x8 valeurs de sortie
*
*/

void applique_idct(const int16_t freq_bloc[8][8],int16_t spatial_bloc[8][8]);
/**
 * convertit un pixel YCbCr en RGB (dans l'espace 8 bits par composante)
 * les valeurs RGB résultantes sont saturées entre 0 et 255
 * @param y composante de luminance
 * @param cb composante de chrominance bleue
 * @param cr composante de chrominance rouge 
 * @param r  pointeur où stocker la composante rouge
 * @param g  pointeur où stocker la composante verte
 * @param b  pointeur où stocker la composante bleue
 */

void ycbcr_vers_rgb(uint8_t y,uint8_t cb,uint8_t cr,
               uint8_t *r,uint8_t *g,uint8_t *b);




#endif //DECODER_OUTILS_H
