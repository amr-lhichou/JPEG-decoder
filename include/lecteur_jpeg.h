#ifndef LECTEUR_JPEG_H_
#define LECTEUR_JPEG_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "bitstream.h"
#include "huffman.h"
#include "quantification.h"

enum
{
    SOI = 0xD8,
    EOI = 0xD9,
    APP0 = 0xE0,
    COM = 0xFE,
    DQT = 0xDB,
    SOF0 = 0xC0,
    DHT = 0xC4,
    SOS = 0xDA,
    DRI = 0xDD,
};

typedef struct {
    uint8_t iC;
    uint8_t iQ;
    uint8_t h, v;
} composante_t;

typedef struct
{
    uint32_t largeur, longueur;
    uint32_t nb_composantes; 
    composante_t composantes[3];
    quant_table_t quant_tables[4];
    huffman_table_t huffman_tables[2][2];
    // uint32_t h_max;
    // uint32_t v_max;
} jpeg_image_t;
/* 
* Fonction: lecteur_jpeg
* Spec: extraction de données du fichier JPEG
* 
* @f: Bitstream du fichier JPEG
*
* @return: une structure contenant tous les infos du JPEG
*/
jpeg_image_t* decode_jpeg(Bitstream *f);

/*
 * Fonction: traiter_APP0
 * Spec: Traite la section APP0 de l'image
 * 
 * @f: Le bitstream
 * 
 * @return: Rien
 */
void traiter_APP0(Bitstream *f);

/*
 * Fonction: traiter_COM
 * Spec: Traite la section COM de l'image (nous on l'ignore)
 * 
 * @f: Le bitstream
 * 
 * @return: Rien
 */
void traiter_COM(Bitstream *f);

/*
 * Fonction: traiter_SOF0
 * Spec: Traite la section SOF0 de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_SOF0(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: traiter_DQT
 * Spec: Traite la section DQT de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_DQT(Bitstream *f, jpeg_image_t *img);

/*
 * Fonction: traiter_SHT
 * Spec: Traite la section DHT de l'image et ajoute les informations en relation avec cette section a img
 * 
 * @f: Le bitstream
 * @img: la structure contenant les infos du JPEG
 * 
 * @return: Rien
 */
void traiter_DHT(Bitstream *f, jpeg_image_t *img);


#endif