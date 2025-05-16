#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "bitstream.h"
#include "datastream.h"
#include "lecteur_jpeg.h"
#include "zigzag.h"
#include "idct.h"
#include "ycbcr.h"
#include "huffman.h"
#include "dequantification.h"
#include "ppm.h"

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s fichier.jpeg\n", argv[0]);
        return EXIT_FAILURE;
    }

    // 1. Lecture du JPEG
    Bitstream *f = init_bitstream(argv[1]);
    jpeg_image_t *img = decode_jpeg(f);
    fermer_bitstream(f);


    // 3. Initialiser Datastream
    Datastream *data = init_datastream(img->data);

    uint32_t blocs_horiz = (img->largeur + 7) / 8;
    uint32_t blocs_vert  = (img->longueur + 7) / 8;
    printf("Image: %ux%u, blocs: %ux%u = %u blocks\n",
           img->largeur, img->longueur,
           blocs_horiz, blocs_vert,
           blocs_horiz * blocs_vert);

    // 4. Construire arbres Huffman pour chaque composante
    huffman_noeud_t *arbre_dc[3] = {0};
    huffman_noeud_t *arbre_ac[3] = {0};
    int16_t dc_prev[3]           = {0,0,0};

    for (uint8_t c = 0; c < img->nb_composantes; c++) {
        uint8_t iDC = img->composantes[c].tableH_DC;
        uint8_t iAC = img->composantes[c].tableH_AC;
        arbre_dc[c] = construire_arbre_huffman(
            img->huffman_tables[0][iDC].num_codes,
            img->huffman_tables[0][iDC].symboles
        );
        arbre_ac[c] = construire_arbre_huffman(
            img->huffman_tables[1][iAC].num_codes,
            img->huffman_tables[1][iAC].symboles
        );
    }
    
    // 5. Allouer blocs de pixels
    Bloc_t pixels[blocs_horiz];
    
    // Buffers temporaires
    int16_t bloc1d[64];
    int16_t bloc_freq[8][8];
    int16_t bloc_spat[8][8];
    uint8_t Y[8][8], Cb[8][8], Cr[8][8];
    
    FILE* output = ecrire_ppm_pgm(argv[1], img);
    if (!output) {
        fprintf(stderr, "Error: ecrire_ppm_pgm failed\n");
        return EXIT_FAILURE;
    }

    uint32_t lignes_restantes = img->longueur;

    // 6. Décodage
    for (uint32_t by = 0; by < blocs_vert && lignes_restantes > 0; ++by) {
        for (uint32_t bx = 0; bx < blocs_horiz; ++bx) {
            // Pour chaque composante
            for (uint8_t c = 0; c < img->nb_composantes; ++c) {
                if (bx == 464 && by == 0){
                    printf("Here is the problem\n");
                }
                if (est_vide(data)) {
                    fprintf(stderr, "Warning: flux terminé prématurément\n");
                    break;
                }
                // DC
                int16_t dc_val = decodage_dc(data, arbre_dc[c], dc_prev[c], bx, by);

                dc_prev[c] = dc_val;
                bloc1d[0] = dc_val;
                // AC
                if (decodage_ac(data, arbre_ac[c], bloc1d) != 0) {
                    fprintf(stderr, "Error: AC decode comp %d at block %u,%u\n", c, bx, by);
                    return EXIT_FAILURE;
                }
                // Dequant + zigzag + IDCT
                dequantifie_bloc(bloc1d, img->quant_tables[img->composantes[0].iQ].vals);

                inverse_zigzag(bloc1d, bloc_freq);

                applique_idct(bloc_freq, bloc_spat);

                // Level shift + clamp
                for (int i = 0; i < 8; ++i) for (int j = 0; j < 8; ++j) {
                    int v = bloc_spat[i][j];
                    if (v < 0) v = 0;
                    if (v > 255) v = 255;
                    if (c == 0)        Y[i][j]  = (uint8_t)v;
                    else if (c == 1)   Cb[i][j] = (uint8_t)v;
                    else               Cr[i][j] = (uint8_t)v;
                }
            }
            // Remplissage du bloc pixels
            for (int i = 0; i < 8; ++i) {
                for (int j = 0; j < 8; ++j) {
                    if (img->nb_composantes == 1) {
                        pixels[bx][i][j] = (uint16_t)Y[i][j];
                    } else {
                        uint8_t r, g, b;
                        ycbcr_vers_rgb(Y[i][j], Cb[i][j], Cr[i][j], &r, &g, &b);
                        pixels[bx][i][j] = (r << 16) | (g << 8) | b;

                    }
                }
            }
        }

    uint8_t lignes_a_ecrire = (lignes_restantes >= 8) ? 8 : lignes_restantes;
    ecrire_ligne_blocs(output, blocs_horiz, lignes_a_ecrire, pixels, img);
    lignes_restantes -= lignes_a_ecrire;
    }

    // 7. Écriture fichier
    printf("Décodage terminé\n");
    fclose(output);

    return EXIT_SUCCESS;
}
