#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "zigzag.h"
#include "idct.h"
#include "idct_rapide.h"
#include "ycbcr.h"
#include "huffman.h"
#include "dequantification.h"
#include "ppm.h"
#include "upsampling.h"

bool rapide = false; // determine si on utilise l'iDCT rapide ou pas

void decoder_composante_blocs(Datastream *data,
                              quant_table_t quant_table[],
                              huffman_noeud_t *arbre_dc,
                              huffman_noeud_t *arbre_ac,
                              composante_t *comp,
                              int16_t *dc_prev,
                              uint8_t blocs_out[][8][8]) {
        for (int hv = 0; hv < comp->h*comp->v; hv++) {
            // Lire bloc Huffman (DC + AC)
            int16_t bloc1d[64] = {0};
            int32_t bloc_freq[8][8];
            int16_t bloc_spat[8][8];

            int16_t dc_val = decodage_dc(data, arbre_dc, *dc_prev);
            *dc_prev = dc_val;
            bloc1d[0] = dc_val;

            if (decodage_ac(data, arbre_ac, bloc1d) != 0) {
                fprintf(stderr, "Erreur AC bloc h=%d v=%d\n", hv / 2, hv % 2);
                continue;
            }

            // Dequantification
            dequantifie_bloc(bloc1d, quant_table->vals);

            // Zigzag inverse
            inverse_zigzag(bloc1d, bloc_freq);

            // IDCT
            if (rapide){
                idct_2d(bloc_freq, bloc_spat);
            } else {
                applique_idct(bloc_freq, bloc_spat);
            }

            // Level shift + clamp -> uint8_t
            for (int i = 0; i < 8; ++i){
                for (int j = 0; j < 8; ++j) {
                    int val = bloc_spat[i][j];
                    if (val < 0) val = 0;
                    if (val > 255) val = 255;
                    blocs_out[hv][i][j] = val;
                }
            }  
        }
}

int main(int argc, char **argv)
{
    char *nom_fichier;
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-v") == 0) {
            verbose = true;
        } else if (strcmp(argv[i], "-r") == 0) {
            rapide = true;
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Option inconnue : %s\n", argv[i]);
            fprintf(stderr, "Usage: %s [-v pour verbose] [-r pour rapide] fichier.jpeg\n", argv[0]);
            return EXIT_FAILURE;
        } else {
            // On suppose que c’est le nom du fichier
            nom_fichier = argv[i];
        }
    }

    // 1. Lecture du JPEG
    Bitstream *f = init_bitstream(nom_fichier);
    jpeg_image_t *img = decode_jpeg(f);
    fermer_bitstream(f);

    // 2. verification des facteur d'échantillonage
    if (!sous_echantillonage_valide(img)){
        printf("Erreur: Les contraintes sur les facteurs d'échantillonage ne sont pas respectées.\n");
        return EXIT_FAILURE;
    }

    // 3. Initialiser Datastream
    Datastream *data = init_datastream(img->data);

    int h1 = 1, v1 = 1, h2 = 1, v2 = 1, h3 = 1, v3 = 1;

    if (img->nb_composantes > 0) {
        h1 = img->composantes[0].h;
        v1 = img->composantes[0].v;}

    if (img->nb_composantes > 1) {
        h2 = img->composantes[1].h;
        v2 = img->composantes[1].v;
    }

    if (img->nb_composantes > 2) {
        h3 = img->composantes[2].h;
        v3 = img->composantes[2].v;
    }

    uint32_t mcu_horiz = (img->largeur  + (8 * h1 - 1)) / (8 * h1);
    uint32_t mcu_vert  = (img->longueur + (8 * v1 - 1)) / (8 * v1); 
    printf("Image: %ux%u, blocs: %ux%u = %u blocks\n",
           img->largeur, img->longueur,
           mcu_horiz, mcu_vert,
           mcu_horiz * mcu_vert);

    // 4. Construire arbres Huffman pour chaque composante
    huffman_noeud_t *arbre_dc[3] = {0};
    huffman_noeud_t *arbre_ac[3] = {0};
    int16_t dc_prev[3] = {0,0,0};
    uint8_t iDC;
    uint8_t iAC;

    for (uint8_t c = 0; c < img->nb_composantes; c++) {
        iDC = img->composantes[c].tableH_DC;
        iAC = img->composantes[c].tableH_AC;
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
    uint32_t pixels[mcu_horiz][v1 * 8][h1 * 8];
    
    uint8_t Ys[h1*v1][8][8], Cbs[h2*v2][8][8], Crs[h3*v3][8][8];
    uint8_t Cbs_up[h1*v1][8][8], Crs_up[h1*v1][8][8];
    
    FILE* output = ecrire_ppm_pgm(nom_fichier, img);
    if (!output) {
        fprintf(stderr, "Error: ecrire_ppm_pgm failed\n");
        return EXIT_FAILURE;
    }

    int lignes_restantes = img->longueur;
    uint8_t lignes_a_ecrire;
    uint8_t r, g, b; // pour les images colores
    int i_bloc;
    int j_bloc;
    int row;
    int col;

    // 6. Décodage
    for (uint32_t by = 0; by < mcu_vert && lignes_restantes > 0; ++by) {
        for (uint32_t bx = 0; bx < mcu_horiz; ++bx) {
            // Pour chaque composante
            decoder_composante_blocs(data, &(img->quant_tables[img->composantes[0].iQ]), arbre_dc[0], arbre_ac[0], &(img->composantes[0]), &dc_prev[0], Ys);
            if (img->nb_composantes != 1){
                decoder_composante_blocs(data, &(img->quant_tables[img->composantes[1].iQ]), arbre_dc[1], arbre_ac[1], &(img->composantes[1]), &dc_prev[1], Cbs);
                decoder_composante_blocs(data, &(img->quant_tables[img->composantes[2].iQ]), arbre_dc[2], arbre_ac[2], &(img->composantes[2]), &dc_prev[2], Crs);
                upsample_composante(Cbs, Cbs_up, h1, v1, h2, v2);
                upsample_composante(Crs, Crs_up, h1, v1, h3, v3);
            }
            // Remplissage du bloc pixels
            for (int k = 0; k < h1 * v1; k++) {
                i_bloc = k / h1;  // ligne du bloc dans le MCU
                j_bloc = k % h1;  // colonne du bloc dans le MCU

                for (int i = 0; i < 8; i++) {
                    for (int j = 0; j < 8; j++) {
                        row = i_bloc * 8 + i;
                        col = j_bloc * 8 + j;

                        if (img->nb_composantes == 1) {
                            pixels[bx][row][col] = Ys[k][i][j];
                        } else {
                            ycbcr_vers_rgb(Ys[k][i][j], Cbs_up[k][i][j], Crs_up[k][i][j], &r, &g, &b);
                            pixels[bx][row][col] = (r << 16) | (g << 8) | b;
                        }
                    }
                }
            }

        }

    lignes_a_ecrire = (lignes_restantes >= v1 * 8) ? v1 * 8 : lignes_restantes;
    ecrire_ligne_blocs(output, mcu_horiz, lignes_a_ecrire,v1, h1 ,pixels, img);
    lignes_restantes -= lignes_a_ecrire;
    }

    // 7. Écriture fichier
    printf("Décodage terminé\n");
    fclose(output);

    // 8. Libération mémoire
    for (uint8_t c = 0; c < img->nb_composantes; c++) {
        liberer_arbre_huffman(arbre_dc[c]);
        liberer_arbre_huffman(arbre_ac[c]);
    }
    liberer_memoire_image(img);
    liberer_memoire_datastream(data);



    return EXIT_SUCCESS;
}
