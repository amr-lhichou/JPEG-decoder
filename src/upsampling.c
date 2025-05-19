#include "../include/upsampling.h"

bool sous_echantillonage_valide(jpeg_image_t *img){
    if (img->nb_composantes == 1)
        return true;
    uint8_t hv1 = img->composantes[0].h * img->composantes[0].v;
    uint8_t hv2 = img->composantes[1].h * img->composantes[1].v;
    uint8_t hv3 = img->composantes[2].h * img->composantes[2].v;
    if (!(hv1 >= 1 && hv1 <= 4) && (hv2 >= 1 && hv2 <= 4) && (hv3 >= 1 && hv3 <= 4)){
        printf("Erreur: intervalle des facteurs!\n");
        exit(4);
    }
    if (!(hv1 + hv2 + hv3 <= 10)){
        printf("Erreur: somme des facteurs d'echantillonage plus grand que 10!\n");
        exit(4);
    }
    if (!(hv1 % hv2 == 0 && hv1 % hv3 == 0)){
        printf("Erreur: Facteur Cb ou Cr n'est pas un diviseur du cel de Y!\n");
        exit(4);
    }
    return true;
}


void upsample_composante(uint8_t in[][8][8], uint8_t out[][8][8], int hY, int vY, int h, int v) {
    int facteur_h = hY / h;
    int facteur_v = vY / v;
    int blocs_largeur_out = hY;
    int bloc_x;
    int bloc_y;
    int x, y;
    int p2, i2, j2;
    uint8_t val;

    for (int p = 0; p < h * v; p++) {
        bloc_x = p % h;
        bloc_y = p / h;

        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                val = in[p][i][j];

                for (int dv = 0; dv < facteur_v; dv++) {
                    for (int dh = 0; dh < facteur_h; dh++) {
                        // position reelle dans le bloc etendue
                        x = (bloc_x * 8 + j) * facteur_h + dh;
                        y = (bloc_y * 8 + i) * facteur_v + dv;

                        // bloc de destination + indices dans le bloc
                        p2 = (y / 8) * blocs_largeur_out + (x / 8);
                        i2 = y % 8;
                        j2 = x % 8;

                        out[p2][i2][j2] = val;
                    }
                }
            }
        }
    }
}

