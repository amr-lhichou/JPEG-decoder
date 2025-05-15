#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "../include/bitstream.h"
#include "../include/datastream.h"
#include "../include/lecteur_jpeg.h"
#include "../include/zigzag.h"
#include "../include/idct.h"
#include "../include/ycbcr.h"
#include "../include/huffman.h"
#include "../include/ppm.h"


int main(int argc, char **argv)
{
    if (argc < 2) {
    	/* 
            Si y'a pas au moins un argument en ligne de commandes, on
    	    boude. 
        */
    	fprintf(stderr, "Usage: %s <option -v pour verbose> fichier.jpeg\n", argv[0]);
    	return EXIT_FAILURE;
    }
    char *nom_fichier;
    if (argc > 2){
        if (strcmp(argv[1], "-v") == 0){
            verbose = true;
            nom_fichier = argv[2];
        }
        else
        {
            fprintf(stderr, "Usage: %s <option -v pour verbose> fichier.jpeg\n", argv[0]);
    	    return EXIT_FAILURE;
        }
    }
    else nom_fichier = argv[1];
;

    // lecture jpeg
    Bitstream *f = init_bitstream(nom_fichier);
    jpeg_image_t *img = decode_jpeg(f);
    fermer_bitstream(f);

    // lecture des données compressées 
    Datastream *data = init_datastream(img->data);

    // construire les arbres de Huffman (DC et AC)
    uint8_t iDC = img->composantes[0].tableH_DC;
    uint8_t iAC = img->composantes[0].tableH_AC;

    huffman_noeud_t *arbre_dc = construire_arbre_huffman(
        img->huffman_tables[0][iDC].num_codes,
        img->huffman_tables[0][iDC].symboles
    );
    printf("---------- DC ------------\n");
    afficher_arbre_huffman(arbre_dc, 0);

    huffman_noeud_t *arbre_ac = construire_arbre_huffman(
        img->huffman_tables[1][iAC].num_codes,
        img->huffman_tables[1][iAC].symboles
    );
    printf("---------- AC ------------\n");
    afficher_arbre_huffman(arbre_ac, 0);

    // initialisation des blocs
    int16_t bloc_1d[64];
    int16_t bloc_freq[8][8];
    int16_t bloc_spatial[8][8];
    uint16_t bloc_final[8][8];
    int16_t dc_prec = 0;

    
    // calcul du nombre total de blocs
    uint32_t blocs_horiz = img->largeur / 8;
    uint32_t blocs_vert = img->longueur / 8;
    uint32_t total_blocs = blocs_horiz * blocs_vert;
    Bloc_t pixels[blocs_vert][blocs_horiz];

    printf("Image: %ux%u → %ux%u blocs, total %u\n", img->largeur, img->longueur, blocs_horiz, blocs_vert, total_blocs);


    // decoder tous les blocs
    for ( uint32_t i = 0; i < blocs_vert; i++ ) {
        for (uint32_t j = 0; j < blocs_horiz; j++){

            if (est_vide(data))
            {
                fprintf(stderr, "Fin du flux JPEG après %u blocs\n", i*j);
                break;
            }
    
            int16_t dc_val = decodage_dc(data, arbre_dc, dc_prec);
            if (dc_val == -1) {
                fprintf(stderr, "Erreur DC au bloc (%u,%u)\n", i, j);
                break;
            }
            dc_prec = dc_val;
            bloc_1d[0] = dc_prec;
        
        
            if (decodage_ac(data, arbre_ac, bloc_1d) != 0) {
                fprintf(stderr, "Erreur décodage AC au bloc (%u,%u)\n", i, j);
                return EXIT_FAILURE;
            }
        
        
            // traitement du bloc

            dequantifie_bloc(bloc_1d, img->quant_tables[img->composantes[0].iQ].vals);

            inverse_zigzag(bloc_1d, bloc_freq);
        
            applique_idct(bloc_freq, bloc_spatial);
        
            // conversion en pixels
            for (uint8_t x = 0; x < 8; x++) { 
                for (uint8_t y = 0; y < 8; y++) {
                    int16_t val = bloc_spatial[x][y];
        
                    if (val < 0) val = 0;
                    if (val > 255) val = 255;
        
                    bloc_final[x][y] = (uint8_t)val;
                }
            }
            // Ajouter le bloc final à la liste des pixels
            memcpy(pixels[i][j], bloc_final, sizeof(bloc_final));
        }
    }

    // sauvegarder dans un fichier
    char * output = ecrire_ppm_pgm(nom_fichier, img, blocs_vert, blocs_horiz, pixels);
    printf("Décodage terminé avec succès. Image écrite dans %s\n", output);

    /* On se congratule. */
    return EXIT_SUCCESS;
}