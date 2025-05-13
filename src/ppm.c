#include "../include/ppm.h"



void ecrire_bloc(FILE* output, const uint16_t bloc[8][8]){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            fprintf(output, "%c", bloc[i][j]);
        }
    }
}

char* ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img, Pixels_t *pixels){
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
    Bloc_t *bloc = pixels->tete;
    while (bloc != NULL){
        ecrire_bloc(f, bloc->bloc);
        bloc = bloc->suiv;
    }

    fclose(f);
    return nom_sans_extension;
}
