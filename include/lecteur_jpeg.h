#ifndef LECTEUR_JPEG_H_
#define LECTEUR_JPEG_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "bitstream.h"
#include "huffman.h"
#include "quantification.h"


typedef struct
{
    uint32_t largeur, longeur;
    uint32_t nb_composants; 
    composant_t composants[3];
    huffman_table_t huffman_tables[2][2];
    quant_table_t quant_table[4];
} jpeg_image_t;
// test comment

/* 
* Fonction: lecteur_jpeg
* Spec: extraction de données du fichier JPEG
* 
* @f: Bitstream du fichier JPEG
*
* @return: une structure contenant tous les infos du JPEG
*/
jpeg_image_t decode_jpeg(Bitstream *f);


#endif