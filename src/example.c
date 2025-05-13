#include <stdlib.h>
#include <stdio.h>
#include "../include/bitstream.h"
#include "../include/datastream.h"
#include "../include/lecteur_jpeg.h"
#include "../include/huffman.h"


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

    Bitstream *f = init_bitstream(argv[1]);
    jpeg_image_t* img = decode_jpeg(f);
    Datastream *data = init_datastream(img->data);

    huffman_noeud_t *arbre_dc = construire_arbre_huffman(img->huffman_tables[0][0].num_codes, img->huffman_tables[0][0].symboles);
    huffman_noeud_t *arbre_ac = construire_arbre_huffman(img->huffman_tables[1][0].num_codes, img->huffman_tables[1][0].symboles);

    int16_t *bloc = calloc(64, sizeof(int16_t));
    uint8_t dc = decodage_dc(data, arbre_dc, 0);
    bloc[0] = dc;
    decodage_ac(data, arbre_ac, bloc);

    printf("[  bloc] ");
    for (int i = 0; i < 64; i++) {
        printf("%x ", (uint16_t)bloc[i]);
    }


    printf("\n");
    fermer_bitstream(f);
    /* On se congratule. */
    return EXIT_SUCCESS;
}