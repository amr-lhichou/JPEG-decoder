#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../include/lecteur_jpeg.h"
#include "../include/bitstream.h"

jpeg_image_t* decode_jpeg(Bitstream *f){
    jpeg_image_t *img = malloc(sizeof(jpeg_image_t));
    uint8_t oct_actuel;
    do{
        oct_actuel = lire_octet(f);
        if (oct_actuel == 0xff){
            oct_actuel = lire_octet(f);
            switch (oct_actuel){
                case SOI:
                    break;
                case APP0:
                    traiter_APP0(f);
                    printf("APP0: Success\n");
                    break;
                case COM:
                    traiter_COM(f);
                    printf("COM: Success\n");
                    break;
                case SOF0:
                    traiter_SOF0(f, img);
                    printf("SOF0: Success\n");
                    break;
                default:
                    break;
            }
        }
    } while (!feof(f->ptr));
    return img;
}

void traiter_APP0(Bitstream *f){
    size_t taille = lire_2_octets(f);
    taille = taille - 2; // on enleve la partie concerant la taille de la section
    if (taille < 5){
        fermer_bitstream(f);
        printf("Erreur: Taille de la section APP0 plus petite que 5.\n");
        exit(1);
    }
    // verification de 'JFIF'
    char jfif_str[5];
    for (int i = 0; i < 5; i++){
        jfif_str[i] = lire_octet(f);
        taille--;
    }
    if (strcmp(jfif_str, "JFIF") != 0){
        fermer_bitstream(f);
        printf("Erreur lors de la lecture de 'JFIF' dans la section APP0.\n");
        exit(1);
    }

    // verification de la version, doit etre 1.1
    if (lire_octet(f) != 0x01){
        fermer_bitstream(f);
        printf("Erreur: Version differente que 1.1 de JFIF (APP0).\n");
        exit(1);
    }
    taille--;
    if (lire_octet(f) != 0x01)
    {
        fermer_bitstream(f);
        printf("Erreur: Version differente que 1.1 de JFIF (APP0).\n");
        exit(1);
    }
    taille--;

    // on passe par les autres octets de la section
    while (taille > 0){
        lire_octet(f);
        taille--;
    }

    return;
}

void traiter_COM(Bitstream *f){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;
    char commentaire[taille];
    for (size_t i = 0; i < taille; i++){
        commentaire[i] = lire_octet(f);
    }
    printf("Commentaire: %s\n", commentaire);
    return;
}

void traiter_SOF0(Bitstream *f, jpeg_image_t *img){
    size_t taille = lire_2_octets(f);
    taille = taille - 2;

    // verification de la precision
    if (lire_octet(f) != 0x08){
        fermer_bitstream(f);
        printf("Erreur: Precision differente que 8 bits (SOF0).\n");
        exit(1);
    }
    taille--;

    // longueur
    img->longueur = lire_2_octets(f);
    taille = taille - 2;
    // largeur
    img->largeur = lire_2_octets(f);
    taille = taille - 2;
    printf("Taille d'image: %ux%u\n", img->longueur, img->largeur);
    // nb composantes
    img->nb_composantes = lire_octet(f);
    taille--;
    printf("Nb composante: %u\n", img->nb_composantes);
    // lire infos des composantes
    for (uint8_t i = 0; i < img->nb_composantes;i++){
        img->composantes[i].iC = lire_octet(f);
        img->composantes[i].h = lire_n_bits(f, 4);
        img->composantes[i].v = lire_n_bits(f, 4);
        img->composantes[i].iQ = lire_octet(f);
        printf("- Composante numero %u:\n", i);
        printf("> iC = %u\n", img->composantes[i].iC);
        printf("> h = %u\n", img->composantes[i].h);
        printf("> v = %u\n", img->composantes[i].v);
        printf("> iQ = %u\n", img->composantes[i].iQ);
        taille = taille - 3;
    }
    if (taille != 0){
        printf("Erreur dans la taille de la section SOF0.\n");
        fermer_bitstream(f);
        exit(1);
    }
    return;
}
