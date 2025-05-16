#include "../include/ppm.h"

void ecrire_ligne_blocs(FILE* output, uint32_t blocs_horiz, uint32_t largeur_image, uint8_t lignes_a_ecrire, Bloc_t ligne[], uint8_t nb_composantes) {
    for (uint8_t j = 0; j < lignes_a_ecrire; j++) {
        uint32_t pixels_ecrits = 0;

        for (uint32_t i = 0; i < blocs_horiz && pixels_ecrits < largeur_image; i++) {
            for (uint8_t k = 0; k < 8 && pixels_ecrits < largeur_image; k++) {
                uint32_t pixel = ligne[i][j][k];

                if (nb_composantes == 1) {
                    // Write grayscale (lowest 8 bits)
                    uint8_t v = pixel & 0xFF;
                    fwrite(&v, 1, 1, output);
                } else if (nb_composantes == 3) {
                    // Write RGB (lowest 3 bytes)
                    uint8_t r = (pixel >> 16) & 0xFF;
                    uint8_t g = (pixel >> 8) & 0xFF;
                    uint8_t b = pixel & 0xFF;
                    fwrite(&r, 1, 1, output);
                    fwrite(&g, 1, 1, output);
                    fwrite(&b, 1, 1, output);
                }

                pixels_ecrits++;
            }
        }
    }
}

char* ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img, uint32_t blocs_vert, uint32_t blocs_horiz, Bloc_t pixels[blocs_vert][blocs_horiz]){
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

    uint32_t lignes_restantes = img->longueur;

    for (uint32_t i = 0; i < blocs_vert && lignes_restantes > 0; i++) {
        uint8_t lignes_a_ecrire = (lignes_restantes >= 8) ? 8 : lignes_restantes;
        ecrire_ligne_blocs(f, blocs_horiz, img->largeur, lignes_a_ecrire, pixels[i], img->nb_composantes);
        lignes_restantes -= lignes_a_ecrire;
    }


    fclose(f);
    return nom_sans_extension;
}
