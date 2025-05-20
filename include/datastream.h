#ifndef DATASTREAM_H_
#define DATASTREAM_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "lecteur_jpeg.h"

typedef struct{
    /* data */
    Cellule_t *oct_courant; // l'octet qu'on lit dans la liste chainee contenant les donnees
    int bit_pos; // position de lecture dans le bit actuel
} Datastream;


/*               Partie Data                */


/*
 * Fonction: init_datastream
 * Spec: Initialiser un flux de bits (Datastream) à partir d'une liste chaînée de données compressées
 *
 * @OGdata: Pointeur vers la structure Data contenant les octets compressés sous forme de liste chaînée
 *
 * @return: Un pointeur vers une structure Datastream initialisée et prête à lire les bits
 *
 * Cette fonction convertit une liste de cellules contenant les octets en un flux lisible bit par bit.
 * Elle initialise également les indices nécessaires pour la lecture progressive.
 */
Datastream *init_datastream(Data *OGdata);

/*
 * Fonction: lire_bit_data
 * Spec: Lire un seul bit depuis le flux de données compressées
 *
 * @data: Pointeur vers la structure Datastream contenant le flux de données JPEG
 *
 * @return: Le bit lu (0 ou 1) sous forme de uint8_t
 *
 * Cette fonction permet une lecture bit par bit en gérant le remplissage de l'octet courant
 * et l'avancement dans le flux si nécessaire.
 */
uint8_t lire_bit_data(Datastream *data);


/*
 * Fonction: lire_n_bits_data
 * Spec: Lire n bits consécutifs depuis le flux de données compressées
 *
 * @data: Pointeur vers la structure Datastream contenant le flux de données JPEG
 * @n: Nombre de bits à lire (uint32_t)
 *
 * @return: Une valeur entière non signée contenant les n bits lus (uint8_t si n ≤ 8, sinon tronqué)
 *
 * Cette fonction assemble les bits lus un par un en une seule valeur entière.
 * Elle est utilisée pour récupérer des données codées sur plusieurs bits, comme des symboles Huffman.
 */
uint32_t lire_n_bits_data(Datastream *data, uint32_t n);

/*
 * Fonction: est_vide
 * Spec: Vérifie si le flux de données est vide (plus de bits à lire)
 *
 * @data: Pointeur vers la structure Datastream
 *
 * @return: true si tous les bits du flux ont été lus, false sinon
 *
 * Cette fonction permet de savoir si la fin du flux de données compressées a été atteinte,
 * ce qui est utile pour terminer le décodage.
 */
bool est_vide(Datastream *data);

void liberer_memoire_datastream(Datastream *data);

#endif