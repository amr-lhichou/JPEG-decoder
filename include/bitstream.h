#ifndef BITSTREAM_H_
#define BITSTREAM_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
    FILE* ptr; // ptr vers le fichier
    uint8_t oct; // l'octet qu'on lit actuellement
    int bit_pos; // position de lecture dans le bit actuel
} Bitstream;

/*        Partie Fichiers          */

/* 
* Fonction: init_bitsream
* Spec: initialise le fichier dont on lit les informations
* 
* @nom_fichier : fichier à initialiser
*
* @return: un pointeur vers un fichier (du type FILE*)
*/
Bitstream* init_bitstream(char* nom_fichier);

/* 
* Fonction: fermer_bitsream
* Spec: ferme le fichier dont on lit les informations
* 
* @fichier : Bitstream a fermer
*
* @return: Rien
*/
void fermer_bitstream(Bitstream *fichier);

/* 
* Fonction: lire_bit
* Spec: lit un bit du fichier
* 
* @fichier : fichier en mode lecture
*
* @return: le premier bit à lire dans le fichier
*/
uint8_t lire_bit(Bitstream *fichier);

/* 
* Fonction: lire_n_bit
* Spec: lit n bits du fichier
* 
* @fichier : fichier en mode lecture
* @n : nombre de bits à lire
*
* @return: les premiers n bits à lire dans le fichier
*/
uint32_t lire_n_bits(Bitstream *fichier, uint32_t n);

/* 
* Fonction: lire_octet
* Spec: lit un octet du fichier
*
* @fichier : fichier en mode lecture
* 
* @return: le premier octet à lire dans le fichier
*/
uint8_t lire_octet(Bitstream *fichier);

/* 
* Fonction: lire_2_octets
* Spec: lit 2 octets consecutifs du fichier
*
* @fichier : fichier en mode lecture
* 
* @return: les 2 premiers octets à lire dans le fichier
*/
uint16_t lire_2_octets(Bitstream *fichier);

#endif