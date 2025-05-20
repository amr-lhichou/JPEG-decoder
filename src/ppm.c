#include "../include/ppm.h"

void ecrire_ligne_blocs(FILE* output, uint32_t blocs_horiz, uint8_t lignes_a_ecrire, uint8_t v1, uint8_t h1, uint32_t ligne[][v1 *8][h1*8], jpeg_image_t *img) {
    uint32_t pixels_ecrits;
    uint32_t pixel;
    uint8_t v;
    uint8_t r;
    uint8_t g;
    uint8_t b;
    for (uint8_t j = 0; j < lignes_a_ecrire; j++)
    {
        pixels_ecrits = 0;

        for (uint32_t i = 0; i < blocs_horiz && pixels_ecrits < img->largeur; i++) {
            for (uint8_t k = 0; k < h1 * 8 && pixels_ecrits < img->largeur; k++) {
                pixel = ligne[i][j][k];

                if (img->nb_composantes == 1) {
                    v = pixel & 0xFF;
                    fwrite(&v, 1, 1, output);
                } else if (img->nb_composantes == 3) {
                    r = (pixel >> 16) & 0xFF;
                    g = (pixel >> 8) & 0xFF;
                    b = pixel & 0xFF;
                    fwrite(&r, 1, 1, output);
                    fwrite(&g, 1, 1, output);
                    fwrite(&b, 1, 1, output);
                }

                pixels_ecrits++;
            }
        }
    }
}

FILE* ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img){
    char *nom_sans_extension = malloc(strlen(nom_fichier) * sizeof(char) + 1);
    strcpy(nom_sans_extension, nom_fichier);
    nom_sans_extension = strtok(nom_sans_extension, ".");
    FILE *f;
    if (img->nb_composantes == 1){ // PGM
        f = fopen(strcat(nom_sans_extension, ".pgm"), "wb");
        fprintf(f, "P5\n");
    } else { // PPM
        f = fopen(strcat(nom_sans_extension, ".ppm"), "wb");
        fprintf(f, "P6\n");
    }
    fprintf(f, "%u %u\n", img->largeur, img->longueur);
    fprintf(f, "255\n");
    free(nom_sans_extension);
    return f;
}
