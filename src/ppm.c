#include "../include/ppm.h"

void ecrire_ligne_blocs(FILE* output, uint32_t blocs_horiz, Bloc_t ligne[]){
    for (uint8_t j = 0; j < 8; j++){
        for (uint32_t i = 0; i < blocs_horiz; i++){
            for (uint8_t k = 0; k < 8; k++){
                fprintf(output, "%c", ligne[i][j][k]);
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
        f = fopen(strcat(nom_sans_extension, ".pgm"), "w");
        fprintf(f, "P5\n");
    } else { // PPM
        f = fopen(strcat(nom_sans_extension, ".ppm"), "w");
        fprintf(f, "P6\n");
    }
    fprintf(f, "%u %u\n", img->largeur, img->longueur);
    fprintf(f, "255\n");

    for (uint32_t i = 0; i < img->longueur; i++){
        ecrire_ligne_blocs(f, blocs_horiz, pixels[i]);
    }

    fclose(f);
    return nom_sans_extension;
}
