#include "../include/ppm.h"

/* Pour l'instant ce fichier peut ecrire un seul bloc de pixels (8x8), donc marche pour invaders */

void ecrire_bloc(FILE* output, const uint16_t bloc[8][8]){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            fprintf(output, "%u ", bloc[i][j]);
        }
    }
}

void ecrire_ppm_pgm(char * nom_fichier, jpeg_image_t *img, const uint16_t bloc[8][8]){
    FILE *f = fopen(nom_fichier, "wb");
    if (img->nb_composantes == 1){ // PGM
        fprintf(f, "P5\n");
    } else { // PPM
        fprintf(f, "P6\n");
    }
    fprintf(f, "%u %u\n", img->largeur, img->longueur);
    fprintf(f, "255\n");
    ecrire_bloc(f, bloc);
}
