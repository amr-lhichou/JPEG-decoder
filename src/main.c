#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "../include/bitstream.h"
#include "../include/datastream.h"
#include "../include/lecteur_jpeg.h"
#include "../include/huffman.h"
#include "../include/ppm.h"


int main(int argc, char **argv)
{
    if (argc != 2) {
    	/* 
            Si y'a pas au moins un argument en ligne de commandes, on
    	    boude. 
        */
    	fprintf(stderr, "Usage: %s fichier.jpeg\n", argv[0]);
    	return EXIT_FAILURE;
    }

    // lecture jpeg
    Bitstream *f = init_bitstream(argv[1]);
    jpeg_image_t* img = decode_jpeg(f);

    // lecture des données compressées 
    Datastream *data = init_datastream(img->data);

    //  construire les arbres du Huffman
    huffman_noeud_t *arbre_dc = construire_arbre_huffman(img->huffman_tables[0][0].num_codes, img->huffman_tables[0][0].symboles);
    huffman_noeud_t *arbre_ac = construire_arbre_huffman(img->huffman_tables[1][0].num_codes, img->huffman_tables[1][0].symboles);

    // initialisation des blocs
    int16_t bloc_1d[64];
    int16_t bloc_freq[8][8];
    int16_t bloc_spatial[8][8];
    uint16_t bloc_final[8][8];

    int16_t dc_prec = 0;

    // version simple ( 1 bloc image 8x8 N&B )
    uint8_t dc = decodage_dc(data, arbre_dc, dc_prec);
    bloc_1d[0] = dc;
    decodage_ac(data, arbre_ac, bloc_1d);

    // traitement du bloc
    inverse_zigzag(bloc_1d, bloc_freq);
    dequantifie_bloc(bloc_freq, (uint8_t (*)[8])img->quant_tables[0].vals);
    applique_idct(bloc_freq, bloc_spatial);

    // conversion en pixels
    for (uint8_t i = 0; i < 8; i++) {
        for (uint8_t j = 0; j < 8; j++) {
            int16_t val = bloc_spatial[i][j] + 128;

            if (val < 0) val = 0;
            if (val > 255) val = 255;

            bloc_final[i][j] = (uint8_t)val;
        }
    }

    fermer_bitstream(f);

    // sauvegarder dans un fichier
    char *nom_fichier = "invader.pgm";
    ecrire_ppm_pgm(nom_fichier, img, bloc_final);
    printf("Décodage terminé avec succès. Image écrite dans %s\n", nom_fichier);

    /* On se congratule. */
    return EXIT_SUCCESS;
}